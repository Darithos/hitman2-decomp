// Differential test: DBREAD_Next (0x005C1050, __thiscall, no stack argument) against the original code. [this] = a cursor into a random byte stream; the first byte's low 6 bits are driven over
// ALL 64 types (types 0..11 matter: the jump table has 11 entries, t > 10 returns without moving), the high two bits random. The stream holds NUL bytes at random places so the
// `repne scasb` string case (types 3, 4) terminates inside the block (a zeroed tail is kept as a guard). EAX is compared in full.
#include "lab.h"
#include "../../src/engine/DBREAD_Next.cpp"

LAB_TEST(0x005C1050, 80, DBREAD_Next) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C1050;
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t stream[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        for (uint32_t k = 0; k < sizeof stream; ++k) if (c.rng.below(8) == 0) stream[k] = 0;
        memset(stream + 0x100, 0, 0x20);
        const uint32_t off = c.rng.below(0x40);
        const uint32_t type = (i % 70 < 64) ? (uint32_t)(i % 70) : c.rng.below(64);
        stream[off] = (uint8_t)((c.rng.u32() & 0xC0u) | type);
        lab::putp(self, 0, stream + off);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::DBREAD_Next(self, nullptr); });
    }
}
