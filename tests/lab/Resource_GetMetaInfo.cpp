// Differential test: Resource_GetMetaInfo (0x0042A7B0): e = [this]; f = *e; f&2 == 0 -> EAX = 0; else EAX = e + 1 (f&1 == 0) or e + strlen(e+1) + 2 (f&1 != 0; `repne scasb`). The record is a
// separate buffer; the string after the flag byte has a chosen length (including 0 = the NUL right after the flag byte) and a NUL always exists inside the buffer. All four flag
// combinations are driven; the upper flag bits are random. Full EAX compared.
#include "lab.h"
#include "../../src/engine/Resource_GetMetaInfo.cpp"

LAB_TEST(0x0042A7B0, 39, Resource_GetMetaInfo) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042A7B0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t rec[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        const uint32_t len = c.rng.below(60);                       // strlen(rec+1)
        for (uint32_t j = 1; j <= len; ++j) if (rec[j] == 0) rec[j] = 'k';
        rec[1 + len] = 0;
        rec[0] = (uint8_t)((rec[0] & 0xFCu) | c.rng.below(4));      // bits 0 and 1 in every combination
        lab::putp(self, 0, rec);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::Resource_GetMetaInfo(self, nullptr); });
    }
}
