// Differential test: ZGateLightSpotMaster_vf110 (0x00444330) against the original code. The three direct callees are mocked (tests/lab/callmock.h):
//   0x00442E70  __thiscall(this, stream), RET 4: logs both and scribbles the dword at this+0x1C, so the log shows that the original reads [this+0x1C] AFTER this call (R3)
//   0x005C08F0  __thiscall on the stream (stream, value), RET 4: logs both; returns a random full EAX (the value that is in EAX when the original calls 0x005BF900)
//   0x005BF900  __thiscall(stream), no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the 0x005C08F0 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGateLightSpotMaster_vf110.cpp"

namespace {
uint32_t __fastcall ZGateLightSpotMaster_vf110_M442E70(void* self, void*, void* stream) {
    lab::rec(0x00442E70, self, stream);
    lab::put32(self, 0x1C, lab::ret32());
    lab::put32(self, 0x20, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ZGateLightSpotMaster_vf110_M5C08F0(void* self, void*, uint32_t value) {
    lab::rec(0x005C08F0, self, value);
    return lab::ret32();
}
uint32_t __cdecl ZGateLightSpotMaster_vf110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void ZGateLightSpotMaster_vf110_M5BF900() {   // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call ZGateLightSpotMaster_vf110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00444330, 37, ZGateLightSpotMaster_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00444330;
    lab::CallMocks cm;
    cm.mock(0x00442E70, (void*)&ZGateLightSpotMaster_vf110_M442E70);
    cm.mock(0x005C08F0, (void*)&ZGateLightSpotMaster_vf110_M5C08F0);
    cm.mock(0x005BF900, (void*)&ZGateLightSpotMaster_vf110_M5BF900);
    cm.sites({0x00444339, 0x00444344, 0x0044434B});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(o, st); }, [&] { return h2::impl::ZGateLightSpotMaster_vf110(o, nullptr, st); });
    }
}
