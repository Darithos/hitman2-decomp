// Differential test: ZItemContainer_vf110 (0x00478E40) against the original code. All three direct calls are mocked (callmock.h);
// EAX is the result of the last one (0x005BF900).
// 0x005BF900 is a naked pass-through mock that, like the real callee, about half the time returns WITHOUT writing EAX but its low byte (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
// otherwise a full random EAX: the entry EAX of that call is the full result of 0x005C08F0 (random 32 bits), so the full-EAX compare proves the reimplementation preloads it.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf110.cpp"

namespace {
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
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

// Base-class part: the mock rewrites this+0x88 half of the time, which the original reads right afterwards (proves the field is read after the call).
static uint32_t __fastcall M00473580(void* self, void*, void* arg) {
    lab::rec(0x00473580, self, arg);
    if (lab::ret32() & 1) lab::put32(self, 0x88, lab::ret32());
    return lab::ret32();
}

LAB_TEST(0x00478E40, 40, ZItemContainer_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00478E40;
    lab::CallMocks cm;
    cm.mock(0x00473580, (void*)&M00473580);
    cm.mock(0x005C08F0, (void*)&lab::MockU32<0x005C08F0, uint32_t>::fn);        // thiscall on arg, 1 stack arg
    cm.mock(0x005BF900, (void*)&M5BF900);                                       // thiscall on arg, no stack args; result = EAX of the function (may keep the entry EAX)
    cm.sites({0x00478E49, 0x00478E57, 0x00478E5E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x98];
    alignas(16) uint8_t arg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); },
                  [&] { return h2::impl::ZItemContainer_vf110(self, nullptr, arg); });
    }
}
