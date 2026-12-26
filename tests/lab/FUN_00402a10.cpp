// Differential test: FUN_00402a10 (0x00402A10, the string pointer arrives in ECX, plain RET, EAX = pointer to the last '\\' '/' ':' or s-1) against the original code. Strings are built in a mock
// block from a small alphabet that contains the three separators (and look-alikes 0x5B 0x5D 0x2E 0x39 0x3B), with a NUL at a random position (also at offset 0 = the empty string); the
// bytes BEFORE the string are '/' so a reimplementation that reads s-1 would return a different pointer. Separators at the first and the last position are driven. EAX is compared in full
// (an absolute pointer into the block: identical for both runs).
#include "lab.h"
#include "../../src/engine/FUN_00402a10.cpp"

LAB_TEST(0x00402A10, 47, FUN_00402a10) {
    typedef uint32_t(__thiscall * Fn)(const void*);
    const Fn original = (Fn)0x00402A10;
    alignas(16) uint8_t buf[0x60];
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    static const uint8_t kAlpha[] = {'a', 'b', 'Z', '0', '.', 0x5C, '/', ':', 0x5B, 0x5D, 0x2E, 0x39, 0x3B, 0x5C, '/', ':', 0xFF};
    for (int i = 0; i < 4000; ++i) {
        memset(buf, '/', 8);                                          // before the string
        const size_t off = 8 + (i % 3);                               // the string starts here
        const size_t len = (i % 17 == 0) ? 0 : c.rng.below(0x30);
        for (size_t k = 0; k < len; ++k) buf[off + k] = kAlpha[c.rng.below(sizeof kAlpha)];
        buf[off + len] = 0;
        for (size_t k = off + len + 1; k < sizeof buf; ++k) buf[k] = (uint8_t)c.rng.u32();
        switch (i % 9) {
            case 1: if (len) buf[off] = 0x5C; break;                  // separator only at the first character
            case 2: if (len) buf[off + len - 1] = '/'; break;         // at the last
            case 3: for (size_t k = 0; k < len; ++k) buf[off + k] = 'x'; break;     // none at all
            case 4: if (len) { for (size_t k = 0; k < len; ++k) buf[off + k] = 'x'; buf[off] = ':'; } break;
            default: break;
        }
        const void* s = buf + off;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s); }, [&] { return h2::impl::FUN_00402a10(s, nullptr); });
    }
}
