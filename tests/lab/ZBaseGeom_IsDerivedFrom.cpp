// Differential test: ZBaseGeom_IsDerivedFrom (0x005BDB40) against the original. The geom's type record (this+0x54) is null (answer = typeId == 0x200002), or a record whose
// list of class nodes (record+0x0C, node+0x0C ...; the type id is the UNALIGNED dword at node+0x23) is searched. The full EAX is compared: a hit leaves the node pointer in the upper 24 bits.
#include "lab.h"
#include "../../src/engine/ZBaseGeom_IsDerivedFrom.cpp"

LAB_TEST(0x005BDB40, 54, ZBaseGeom_IsDerivedFrom) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005BDB40;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t rec[0x40];
    alignas(16) uint8_t node[5][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (auto& n : node) sc.add(n, sizeof n);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        for (auto& n : node) lab::fill(c.rng, n, sizeof n);
        const uint32_t len = c.rng.below(6);                          // 0..5 nodes in the list
        lab::putp(self, 0x54, c.rng.below(5) == 0 ? nullptr : rec);
        lab::put32(rec, 0x0C, len ? (uint32_t)(uintptr_t)node[0] : 0u);
        for (uint32_t k = 0; k < 5; ++k) lab::put32(node[k], 0x0C, k + 1 < len ? (uint32_t)(uintptr_t)node[k + 1] : 0u);
        uint32_t typeId;
        switch (c.rng.below(5)) {
            case 0: typeId = 0x00200002u; break;                                      // the default type (null record answer)
            case 1: typeId = len ? lab::get32(node[c.rng.below(len)], 0x23) : c.rng.u32(); break;   // a type that is in the list (any position)
            case 2: typeId = lab::get32(node[4], 0x23); break;                        // present only when the list is full length
            case 3: typeId = lab::get32(node[0], 0x23) ^ 1u; break;
            default: typeId = c.rng.u32(); break;
        }
        if (c.rng.below(6) == 0 && len) lab::put32(node[c.rng.below(len)], 0x23, 0x00200002u);   // the default id sitting in the list as well
        if (c.rng.below(8) == 0 && len > 1) lab::put32(node[1], 0x23, lab::get32(node[0], 0x23));  // duplicates: the FIRST match wins
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, typeId); }, [&] { return h2::impl::ZBaseGeom_IsDerivedFrom(self, nullptr, typeId); });
    }
}
