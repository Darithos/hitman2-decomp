// Differential test: FUN_005b3290 (0x005B3290, __stdcall free function: ECX/EDX are not read, RET 8). Looks a name up in a table of (name pointer, value) pairs (the list ends at a null name)
// and returns the value of the first pair whose name equals the string. Names and the searched string are drawn from the alphabet {a,b} with length 0..4 so equal strings, equal prefixes
// (the second byte of the two-byte compare step), differing first/second bytes and an empty string all occur; the table has 0..6 pairs. EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b3290.cpp"

LAB_TEST(0x005B3290, 99, FUN_005b3290) {
    typedef uint32_t(__stdcall * Fn)(const uint32_t*, const char*);
    const Fn original = (Fn)0x005B3290;
    alignas(16) uint32_t tbl[16];
    alignas(16) char names[7][8];
    alignas(16) char key[8];
    lab::Scene sc;
    sc.add(tbl, sizeof tbl);
    sc.add(names, sizeof names);
    sc.add(key, sizeof key);
    auto gen = [&](char* s) {
        const uint32_t len = c.rng.below(5);
        for (uint32_t k = 0; k < len; ++k) s[k] = (char)('a' + c.rng.below(2));
        s[len] = 0;
        for (uint32_t k = len + 1; k < 8; ++k) s[k] = (char)c.rng.u32();
    };
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, tbl, sizeof tbl);
        const uint32_t cnt = c.rng.below(7);
        for (uint32_t k = 0; k < 7; ++k) gen(names[k]);
        for (uint32_t k = 0; k < cnt; ++k) lab::putp(tbl, 8 * k, names[k]);
        lab::put32(tbl, 8 * cnt, 0);
        gen(key);
        if (cnt > 0 && c.rng.below(3) == 0) std::memcpy(key, names[c.rng.below(cnt)], 8);   // a present name
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(tbl, key); },
                  [&] { return h2::impl::FUN_005b3290(nullptr, nullptr, tbl, key); });
    }
}
