// Differential test: ZPlayer_vf379 (0x0045F5A0) against the original code.
#include "lab.h"
#include "../../src/player/ZPlayer_vf379.cpp"

LAB_TEST(0x0045F5A0, 31, ZPlayer_vf379) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // EAX = idx (entry->+0x10, read before the store)
    const Fn original = (Fn)0x0045F5A0;
    alignas(16) uint8_t obj[0x9B9 + 4 * 24 + 0x20], entry[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(entry, sizeof entry);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, entry, sizeof entry);
        void* e = entry;
        const uint32_t idx = c.rng.below(20);
        lab::put32(entry, 0x10, idx);
        switch (c.rng.below(8)) {
            case 0: lab::put32(obj, 0x9B5, idx); break;                          // equal high-water mark
            case 1: lab::put32(obj, 0x9B5, 0xFFFFFFFF); break;                   // unsigned compare: never raised
            case 2: lab::put32(obj, 0x9B5, 0); break;                            // raised unless idx == 0
            case 3: lab::put32(obj, 0x9B5, idx - 1); break;                      // just below: raised
            case 4: e = obj + 0x9A5; lab::put32(obj, 0x9B5, c.rng.below(24)); break;   // entry->+0x10 is the high-water field itself
            case 5: {                                                            // entry->+0x10 is a table slot that the store may overwrite
                const uint32_t j = c.rng.below(20);
                e = obj + 0x9B9 - 0x10 + 4 * j;
                lab::put32(obj, 0x9B9 + 4 * j, c.rng.below(24));
                lab::put32(obj, 0x9B5, c.rng.below(24));
                break;
            }
            default: break;
        }
        sc.save();
        uint32_t ro = 0;
        lab::Orig(c, [&] { ro = original(obj, e); });
        sc.keepOrig();
        const uint32_t rm = h2::impl::ZPlayer_vf379(obj, nullptr, e);
        c.eq32(ro, rm, "returns idx (entry->+0x10)");
        sc.compare(c, "post-state");
    }
}
