// Differential test: ZLINEOBJ_vf110 (0x004C0BE0) against the original code. The three direct callees are mocked (tests/lab/callmock.h):
//   0x004BB160  __thiscall(this, stream) RET 4, result ignored
//   0x005C0460  __thiscall on the stream (stream, int* dest, count) RET 8: the mock writes a scripted int into dest (this+0x12C) and returns a random full EAX (the value that is in EAX
//               when the original calls 0x005BF900)
//   0x005BF900  __thiscall(stream), no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the 0x005C0460 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLINEOBJ_vf110.cpp"

namespace {
uint32_t __fastcall M5C0460(void* self, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0460, self, dest, count);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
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

LAB_TEST(0x004C0BE0, 42, ZLINEOBJ_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C0BE0;
    lab::CallMocks cm;
    cm.mock(0x004BB160, (void*)&lab::MockU32<0x004BB160, void*>::fn);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004C0BE9, 0x004C0BF9, 0x004C0C00});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZLINEOBJ_vf110(self, nullptr, stream); });
    }
}
