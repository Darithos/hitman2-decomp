// Differential test: ZOMNILIGHT_vf110 (0x00443640) against the original code. The direct callees are mocked (tests/lab/callmock.h):
//   0x00442B80  __thiscall(this, stream), RET 4 (ZLIGHT_vf110): logs this and the stream, returns a random FULL EAX (the EAX the original has at the 0x005BF900 call)
//   0x005BF900  __thiscall on the stream, no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the 0x00442B80 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOMNILIGHT_vf110.cpp"

namespace {
uint32_t __fastcall ZOMNILIGHT_vf110_M442B80(void* self, void*, void* stream) {
    lab::rec(0x00442B80, self, stream);
    return lab::ret32();
}
uint32_t __cdecl ZOMNILIGHT_vf110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                      // record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void ZOMNILIGHT_vf110_M5BF900() {                       // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call ZOMNILIGHT_vf110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00443640, 22, ZOMNILIGHT_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                      // RET 4
    const Fn original = (Fn)0x00443640;
    lab::CallMocks cm;
    cm.mock(0x00442B80, (void*)&ZOMNILIGHT_vf110_M442B80);
    cm.mock(0x005BF900, (void*)&ZOMNILIGHT_vf110_M5BF900);
    cm.sites({0x00443646, 0x0044364D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x40];
    alignas(16) uint8_t stream[2][0x20];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const obj = self[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, st); }, [&] { return h2::impl::ZOMNILIGHT_vf110(obj, nullptr, st); });
    }
}
