// Differential test: ZItemTemplateAmmo_vf111_CopyProps (0x00478720) against the original code. 0x0043F960 (__thiscall, 1 stack arg) is mocked (tests/lab/callmock.h)
// and virtual slot 115 of the source template is mocked: it returns a full EAX whose AL is 0 / 1 / another byte and whose bits 8..31 are junk (compared in full:
// the original returns it unchanged when AL is 0, and the +0x90 dword it loaded last otherwise), and it sometimes rewrites the source fields (the original reads
// them AFTER the call). Some iterations let the source overlap the destination (src = this + 4*k, k in -8..8) to check the read/write interleaving of the seven dword copies.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateAmmo_vf111_CopyProps.cpp"

namespace {
uint32_t __fastcall ZItemTemplateAmmo_vf111_Slot115(void* self, void*, uint32_t typeId) {
    lab::rec(115, self, typeId);
    const uint32_t k = lab::ret32();
    if (k & 1) for (uint32_t off = 0x7C; off <= 0x94; off += 4) lab::put32(self, off, lab::ret32());
    const uint32_t al = (k & 6u) == 0 ? 0u : (k & 6u) == 2 ? 1u : ((k >> 8) & 0xFFu);
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
} // namespace

LAB_TEST(0x00478720, 116, ZItemTemplateAmmo_vf111_CopyProps) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00478720;
    lab::CallMocks cm;
    cm.mock(0x0043F960, (void*)&lab::MockU32<0x0043F960, uint32_t>::fn);
    cm.sites({0x00478729});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&ZItemTemplateAmmo_vf111_Slot115);
    alignas(16) uint8_t big[0x300];
    lab::Scene sc;
    sc.add(big, sizeof big);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, big, sizeof big);
        uint8_t* const self = big + 0x40;
        uint8_t* const src = (i % 4 == 0) ? self + 4 * ((int)c.rng.below(17) - 8)   // overlapping the destination, src below or above this (also src == this)
                                          : big + 0x140;                           // separate objects
        lab::putp(src, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZItemTemplateAmmo_vf111_CopyProps(self, nullptr, src); });
    }
}
