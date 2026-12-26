// Differential test: FUN_005faf00 (0x005FAF00): strcpy-like byte loop to this+0x182, RET 4, EAX = src + strlen(src) + 1. Sources: a separate buffer (lengths 0..40, terminator
// included), and overlaps with the destination where the source lies AHEAD of it (src = dst + k, a backward shift, copied byte by byte forward) or exactly on it. The whole self block and
// the source buffer are the post-state. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005faf00.cpp"

LAB_TEST(0x005FAF00, 29, FUN_005faf00) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005FAF00;
    alignas(16) uint8_t self[0x400];
    alignas(16) uint8_t buf[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        for (auto& b : buf) if (b == 0 && c.rng.below(2)) b = 'x';
        const char* src;
        const uint32_t mode = c.rng.below(4);
        if (mode == 3) {                                         // source ahead of / on the destination
            const uint32_t k = c.rng.below(6);
            uint8_t* s = self + 0x182 + k;
            const uint32_t len = c.rng.below(30);
            for (uint32_t j = 0; j < len; ++j) s[j] = 'a' + (uint8_t)(j % 20);
            s[len] = 0;
            src = reinterpret_cast<const char*>(s);
        } else {                                                 // separate buffer, a terminator at a chosen place
            const uint32_t off = c.rng.below(8), len = c.rng.below(41);
            for (uint32_t j = 0; j < len; ++j) if (buf[off + j] == 0) buf[off + j] = 'q';
            buf[off + len] = 0;
            src = reinterpret_cast<const char*>(buf + off);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::FUN_005faf00(self, nullptr, src); });
    }
}
