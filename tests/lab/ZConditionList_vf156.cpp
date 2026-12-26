// Differential test: ZConditionList_vf156 (0x0046DE10) against the original code. Global fixture: 0x006A8C64 (SysIf) for the +0x38 field stored into the table.
// The table (this->0x5A) is a test block; a1 is 0..15 so every store lands inside it. Returns the address of the +4 slot (full EAX, compared).
// The one outcome not driven: the store-skip when the +4 slot address equals the caller's stack slot of a1 (see src/engine/ZConditionList_vf156.cpp).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf156.cpp"

LAB_TEST(0x0046DE10, 55, ZConditionList_vf156) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046DE10;
    alignas(16) uint8_t self[0x80], table[0x140];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(table, sizeof table);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, table, sizeof table);
        sys.fill(c.rng);
        lab::putp(self, 0x5A, table);
        const uint32_t a1 = c.rng.below(16), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZConditionList_vf156(self, nullptr, a1, a2); });
    }
}
