// Differential test: FUN_00409800 (0x00409800) against the original code (__stdcall, RET 4, one `char**` argument). A 0x100-byte string arena filled from the alphabet {0, '0', '+', 'a'...} (always
// terminated), *pp points somewhere into it; the first character is forced to 0 / '0' / '+' often so every early exit and the "'+' at once" path run. Both the string arena and the pointer cell are
// compared afterwards (the '+' is overwritten with 0 and *pp is advanced). In one of eight cases the pointer cell lives INSIDE the string arena.
#include "lab.h"
#include "../../src/engine/FUN_00409800.cpp"

LAB_TEST(0x00409800, 57, FUN_00409800) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x00409800;
    alignas(16) uint8_t str[0x100];
    alignas(16) uint8_t cell[8];
    lab::Scene sc;
    sc.add(str, sizeof str);
    sc.add(cell, sizeof cell);
    static const uint8_t alpha[] = {0, '0', '+', '+', 'a', 'b', 'c', 'x', '1', 0xFF, ' ', '-'};
    for (int i = 0; i < 8000; ++i) {
        for (size_t j = 0; j < sizeof str; ++j) str[j] = alpha[c.rng.below(sizeof alpha)];
        str[0xFF] = 0;
        lab::fill(c.rng, cell, sizeof cell);
        const uint32_t start = c.rng.below(0x60);
        switch (c.rng.below(8)) {
            case 0: str[start] = 0; break;
            case 1: str[start] = '0'; break;
            case 2: str[start] = '+'; break;
            case 3: str[start] = 'q'; str[start + 1] = '+'; break;
            default: break;
        }
        void* pp = cell;
        if (c.rng.below(8) == 0) {                                     // the pointer cell inside the string arena
            pp = str + 0xF0;
            lab::putp(pp, 0, str + start);
        } else {
            lab::putp(cell, 0, str + start);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pp); }, [&] { return h2::impl::FUN_00409800(nullptr, nullptr, pp); });
    }
}
