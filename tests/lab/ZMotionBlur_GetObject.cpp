// Differential test: ZMotionBlur::GetObject (0x0042F110) against the original code. __thiscall, two stack arguments (RET 8); EAX = the record pointer or 0 (table full). No calls.
// Global g_pSysInterface (0x006A8C64) points at sysblk+0x10 (a private block with room before the object, so that one record can alias the time field: record + 0x3C == sys + 0x38 is the
// original's `cmp edx,ecx`). Table of up to 16 record pointers at this+0x1C, count at this+0x46C. Records get time stamps around the 0x100 limit; the key is sometimes that of an existing record.
#include "lab.h"
#include "../../src/engine/ZMotionBlur_GetObject.cpp"

LAB_TEST(0x0042F110, 217, ZMotionBlur_GetObject) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042F110;
    alignas(16) static uint8_t self[0x480], recs[16][0x48], sysblk[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& r : recs) sc.add(r, sizeof r);
    sc.add(sysblk, sizeof sysblk);
    sc.globalPtr(0x006A8C64, sysblk + 0x10, 0);
    static const int32_t dl[] = {0xFF, 0x100, 0x101, 0, 1, -1, 0x7FFFFFFF, (int32_t)0x80000000, 0x1000};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& r : recs) lab::fill(c.rng, r, sizeof r);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        const uint32_t now = lab::get32(sysblk, 0x10 + 0x3C);
        uint32_t cnt = c.rng.below(18);
        if (cnt > 16) cnt = 16;
        if (c.rng.below(5) == 0) cnt = 16;
        lab::put32(self, 0x46C, cnt);
        for (uint32_t k = 0; k < 16; ++k) {
            lab::putp(self, 0x1C + 4 * k, recs[k]);
            lab::put32(recs[k], 0x3C, now - (uint32_t)(c.rng.below(4) == 0 ? (int32_t)c.rng.u32() : dl[c.rng.below(9)]));
        }
        if (c.rng.below(6) == 0) lab::putp(self, 0x1C + 4 * c.rng.below(16), sysblk + 0x10 + 0x38 - 0x3C);   // alias with the time field
        uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        if (cnt > 0 && c.rng.below(3) == 0) {                         // the key of an existing record (a duplicate key may also occur through the random fill)
            const uint32_t j = c.rng.below(cnt);
            a1 = lab::get32(reinterpret_cast<void*>(static_cast<uintptr_t>(lab::get32(self, 0x1C + 4 * j))), 0);
            a2 = lab::get32(reinterpret_cast<void*>(static_cast<uintptr_t>(lab::get32(self, 0x1C + 4 * j))), 4);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZMotionBlur_GetObject(self, nullptr, a1, a2); });
    }
}
