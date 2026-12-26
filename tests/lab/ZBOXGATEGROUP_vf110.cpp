// Differential test: ZBOXGATEGROUP_vf110 (0x0042F6C0) against the original code. Lab v2: both direct calls are mocked (tests/lab/callmock.h):
//   0x0043F860  __thiscall(this, stream), RET 4; logs `this` and the stream and returns a random full EAX (the value that is in EAX when the original calls 0x005BF900)
//   0x005BF900  __thiscall on the stream, no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing all of EAX (first record byte 0xFF:
//               EAX = (entry EAX & 0xFFFFFF00) | 0xFF; other early exits: only AL), otherwise a full random EAX. The full EAX is compared; the partial cases are only right if the entry
//               EAX was the 0x0043F860 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBOXGATEGROUP_vf110.cpp"

namespace {
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    switch (lab::ret32() & 3) {
        case 0: return (eaxIn & 0xFFFFFF00u) | 0xFFu;                                   // first record byte 0xFF: only AL written
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                  // another early exit: only AL written
        default: return lab::ret32();
    }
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

LAB_TEST(0x0042F6C0, 22, ZBOXGATEGROUP_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042F6C0;
    lab::CallMocks cm;
    cm.mock(0x0043F860, (void*)&lab::MockU32<0x0043F860, uint32_t>::fn);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x0042F6C6, 0x0042F6CD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        void* const st = (c.rng.u32() & 3) ? (void*)stream : (void*)(uintptr_t)c.rng.u32();   // the stream is only passed on, never dereferenced by the mocks
        void* const me = (c.rng.u32() & 3) ? (void*)self : (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(me, st); }, [&] { return h2::impl::ZBOXGATEGROUP_vf110(me, nullptr, st); });
    }
}
