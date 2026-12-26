// Differential test: CConfiguration_ExtractDeviceNameFromNode (0x00415BC0) against the original code. The node id is passed in ECX (a __fastcall-shaped register argument, no stack argument).
// Global fixture: the {key, value} table at 0x006837E8 (8 entries declared = 0x40 bytes), random keys (non-zero) with a terminating 0 key at a random index 0..6; the node is a key of the table
// (every position), 0, or random. The default result is the ADDRESS 0x00680EBC.
#include "lab.h"
#include "../../src/engine/CConfiguration_ExtractDeviceNameFromNode.cpp"

LAB_TEST(0x00415BC0, 50, CConfiguration_ExtractDeviceNameFromNode) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, void*);
    const Fn original = (Fn)0x00415BC0;
    lab::Scene sc;
    sc.global(0x006837E8, 0x40);
    for (int i = 0; i < 6000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t n = c.rng.below(7);                                   // terminator index
        for (uint32_t k = 0; k < 8; ++k) {
            uint32_t key = c.rng.u32() | 1u;
            if (c.rng.below(8) == 0 && k > 0) key = sc.getG<uint32_t>(0x006837E8 + 8 * (k - 1));   // duplicate keys: the first match wins
            sc.setG<uint32_t>(0x006837E8 + 8 * k, k == n ? 0u : key);
        }
        uint32_t node;
        switch (c.rng.below(5)) {
            case 0: node = 0; break;
            case 1: node = c.rng.u32(); break;
            default: node = sc.getG<uint32_t>(0x006837E8 + 8 * c.rng.below(n + 1)); break;   // a key of the table (or the terminator = 0)
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(node, nullptr); },
                  [&] { return h2::impl::CConfiguration_ExtractDeviceNameFromNode(node, nullptr); });
    }
}
