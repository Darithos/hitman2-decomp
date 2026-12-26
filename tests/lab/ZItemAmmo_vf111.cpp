// Differential test: ZItemAmmo_vf111 (0x00478390) against the original code. 0x004735B0 is mocked (tests/lab/callmock.h) and virtual slot 115 of the source item
// is mocked: it returns a full EAX whose AL is 0 / 1 / another byte and whose bits 8..31 are junk (the original returns that EAX unchanged, so it is compared in
// full), and it sometimes rewrites src+0x82 (the original reads it AFTER the call).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemAmmo_vf111.cpp"

namespace {
uint32_t ZItemAmmo_vf111_alMix() {                                       // AL = 0 / 1 / random byte, bits 8..31 junk
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 3u) == 0 ? 0u : (k & 3u) == 1 ? 1u : ((k >> 8) & 0xFFu);
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __fastcall ZItemAmmo_vf111_Slot115(void* self, void*, uint32_t typeId) {
    lab::rec(115, self, typeId);
    if (lab::ret32() & 1) lab::put32(self, 0x82, lab::ret32());
    return ZItemAmmo_vf111_alMix();
}
} // namespace

LAB_TEST(0x00478390, 50, ZItemAmmo_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00478390;
    lab::CallMocks cm;
    cm.mock(0x004735B0, (void*)&lab::MockU32<0x004735B0, uint32_t>::fn);
    cm.sites({0x00478399});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&ZItemAmmo_vf111_Slot115);
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t src[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(src, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZItemAmmo_vf111(self, nullptr, src); });
    }
}
