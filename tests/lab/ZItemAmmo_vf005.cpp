// Differential test: ZItemAmmo_vf005 (0x004783D0) against the original code. Both direct callees are mocked (tests/lab/callmock.h):
//   0x004735F0  __thiscall(this, stream) -> full EAX whose AL is 0 / 1 / another byte and whose bits 8..31 are junk; sometimes rewrites this+0x82 (the original
//               reads that field AFTER the call)
//   0x0042BDC0  __thiscall on the stream (stream, int): random full EAX. The original ends with `mov al,1`, so EAX = (that result & 0xFFFFFF00) | 1 on the
//               success path and the 0x004735F0 result in full on the other one: both compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemAmmo_vf005.cpp"

namespace {
uint32_t ZItemAmmo_vf005_alMix() {                                       // AL = 0 / 1 / random byte, bits 8..31 junk
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 3u) == 0 ? 0u : (k & 3u) == 1 ? 1u : ((k >> 8) & 0xFFu);
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __fastcall ZItemAmmo_vf005_M4735F0(void* self, void*, uint32_t stream) {
    lab::rec(0x004735F0, self, stream);
    if (lab::ret32() & 1) lab::put32(self, 0x82, lab::ret32());
    return ZItemAmmo_vf005_alMix();
}
} // namespace

LAB_TEST(0x004783D0, 44, ZItemAmmo_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004783D0;
    lab::CallMocks cm;
    cm.mock(0x004735F0, (void*)&ZItemAmmo_vf005_M4735F0);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004783D9, 0x004783F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZItemAmmo_vf005(self, nullptr, stream); });
    }
}
