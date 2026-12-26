// Differential test: ZInstance_vf110 (0x00442340) against the original code. Three direct calls are mocked: 0x0043F860(this, obj) (__thiscall, RET 4), 0x005C0240 (a jmp thunk to a
// __thiscall on obj with 2 stack dwords = this+0x5C and 1; the mock writes through the pointer so the post-state proves the right address was passed) and 0x005BF900(obj)
// (__thiscall, no stack args): the original is NOT void, EAX is that last call's result and is compared in full. 0x005BF900 is a naked pass-through mock that, like the real
// callee, returns about half of the time WITHOUT writing EAX fully (EAX = (entry EAX & 0xFFFFFF00) | 0xFF, the `mov al,[edx]` early exit), else a full random EAX; the entry EAX
// the original carries into it is the 0x005C0240 call's full result, so a plain C++ call makes the partial cases differ.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZInstance_vf110.cpp"

namespace {
uint32_t __fastcall Mock_5C0240(void* self, void*, uint32_t p, uint32_t one) {
    lab::rec(0x005C0240, self, p, one);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, lab::ret32());     // the real callee works on the field it is given
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                     // first record byte 0xFF: only AL written, the rest is the entry EAX
    return lab::ret32();
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00442340, 39, ZInstance_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00442340;
    lab::CallMocks cm;
    cm.mock(0x0043F860, (void*)&lab::MockU32<0x0043F860, uint32_t>::fn);
    cm.mock(0x005C0240, (void*)&Mock_5C0240);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00442349, 0x00442356, 0x0044235D});                                  // the three calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZInstance_vf110(self, nullptr, obj); });
    }
}
