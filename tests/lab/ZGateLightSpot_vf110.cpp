// Differential test: ZGateLightSpot_vf110 (0x00443EE0) against the original code. The four direct call sites (three callees) are mocked (tests/lab/callmock.h):
//   0x00442E70  __thiscall(this, stream), RET 4: logs both and scribbles the dwords at this+0x1C / this+0x20 (result ignored by the original)
//   0x005C0240  __thiscall on the stream (stream, dest, count), RET 8 (the exe has a `jmp 0x005C0460` stub there), called twice (dest = this+0x1C, then this+0x20; count 1): logs all, writes a
//               scripted int into dest and returns a random full EAX (the value that is in EAX when the original calls 0x005BF900 is the SECOND call's result)
//   0x005BF900  __thiscall(stream), no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the second 0x005C0240 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGateLightSpot_vf110.cpp"

namespace {
uint32_t __fastcall ZGateLightSpot_vf110_M442E70(void* self, void*, void* stream) {
    lab::rec(0x00442E70, self, stream);
    lab::put32(self, 0x1C, lab::ret32());
    lab::put32(self, 0x20, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ZGateLightSpot_vf110_M5C0240(void* self, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0240, self, dest, count);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl ZGateLightSpot_vf110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void ZGateLightSpot_vf110_M5BF900() {   // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call ZGateLightSpot_vf110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00443EE0, 52, ZGateLightSpot_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00443EE0;
    lab::CallMocks cm;
    cm.mock(0x00442E70, (void*)&ZGateLightSpot_vf110_M442E70);
    cm.mock(0x005C0240, (void*)&ZGateLightSpot_vf110_M5C0240);
    cm.mock(0x005BF900, (void*)&ZGateLightSpot_vf110_M5BF900);
    cm.sites({0x00443EE9, 0x00443EF6, 0x00443F03, 0x00443F0A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x40];
    alignas(16) uint8_t stream[2][0x20];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 4000; ++i) {
        for (auto& s : self) lab::fill(c.rng, s, sizeof s);
        for (auto& s : stream) lab::fill(c.rng, s, sizeof s);
        void* const o = self[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(o, st); }, [&] { return h2::impl::ZGateLightSpot_vf110(o, nullptr, st); });
    }
}
