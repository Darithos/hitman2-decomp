// Differential test: ZCTRLIKLNKOBJ_vf110 (0x0046F810) against the original code. The three direct callees are mocked (tests/lab/callmock.h):
//   0x004704A0  __stdcall(stream) (RET 4, no ECX), result dead
//   0x005C0460  __thiscall on the stream (stream, int* dest, count): the dest is the original's own stack argument slot, so the mock does not log the ADDRESS but the dword that
//               is in it before the call (it must still be `stream`) and the count; it then writes one scripted int into it and returns a random full EAX (the value that is in
//               EAX when the original calls 0x005BF900)
//   0x005BF900  __thiscall(stream), no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the 0x005C0460 result (preload thunk of the reimplementation).
// `this` (ECX) is ignored by the original: the two sides get the same random value to show it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCTRLIKLNKOBJ_vf110.cpp"

namespace {
uint32_t __fastcall ZCTRLIKLNKOBJ_vf110_M4704A0(void* s, void*, uint32_t stream) {      // __thiscall: ECX = the this of vf110, passed through; logged
    lab::rec(0x004704A0, s, stream);
    return lab::ret32();
}
uint32_t __fastcall ZCTRLIKLNKOBJ_vf110_M5C0460(void* self, void*, uint32_t* dest, uint32_t count) {
    lab::rec(0x005C0460, self, count, *dest);
    *dest = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl ZCTRLIKLNKOBJ_vf110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void ZCTRLIKLNKOBJ_vf110_M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call ZCTRLIKLNKOBJ_vf110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0046F810, 36, ZCTRLIKLNKOBJ_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0046F810;
    lab::CallMocks cm;
    cm.mock(0x004704A0, (void*)&ZCTRLIKLNKOBJ_vf110_M4704A0);
    cm.mock(0x005C0460, (void*)&ZCTRLIKLNKOBJ_vf110_M5C0460);
    cm.mock(0x005BF900, (void*)&ZCTRLIKLNKOBJ_vf110_M5BF900);
    cm.sites({0x0046F816, 0x0046F824, 0x0046F82B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, stream, sizeof stream);
        void* const self = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));     // unused by both
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZCTRLIKLNKOBJ_vf110(self, nullptr, stream); });
    }
}
