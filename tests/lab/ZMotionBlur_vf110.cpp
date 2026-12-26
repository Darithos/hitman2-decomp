// Differential test: ZMotionBlur_vf110 (0x0042EE70) against the original code. The three direct callees are mocked (tests/lab/callmock.h):
//   0x0047E340  __thiscall(this, stream), RET 4, result ignored (random EAX)
//   0x005C0240  __thiscall on the stream (stream, int* dest, count=0x10): the mock fills the 16 dwords at dest (this+0x470) with scripted ints and returns a random full EAX
//               (the value that is in EAX when the original calls 0x005BF900)
//   0x005BF900  __thiscall, no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the 0x005C0240 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMotionBlur_vf110.cpp"

namespace {
uint32_t __fastcall ZMotionBlur_vf110_M5C0240(void* self, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0240, self, dest, count);
    for (uint32_t k = 0; k < 16; ++k) lab::put32(dest, k * 4, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl ZMotionBlur_vf110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // current record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void ZMotionBlur_vf110_M5BF900() {   // __thiscall, no stack arguments, RET 0; calls H(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call ZMotionBlur_vf110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0042EE70, 42, ZMotionBlur_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                           // RET 4
    const Fn original = (Fn)0x0042EE70;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, uint32_t>::fn);
    cm.mock(0x005C0240, (void*)&ZMotionBlur_vf110_M5C0240);
    cm.mock(0x005BF900, (void*)&ZMotionBlur_vf110_M5BF900);
    cm.sites({0x0042EE79, 0x0042EE89, 0x0042EE90});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x4C0];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMotionBlur_vf110(self, nullptr, stream); });
    }
}
