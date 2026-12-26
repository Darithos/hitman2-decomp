// Differential test: FUN_00404a00 (0x00404A00, __thiscall(id), RET 4) against the original.
// this = self with a mock vtable: slot 3 (+0xC) is a __fastcall mock (RET 4: frame evidence in the source) logging ECX and the id, returning the
// record pointer p chosen for the case. g_pSysInterface (0x006A8C64) -> sys (0x1710 bytes), sys+0x1708 -> tbl (0x30 bytes: bases at +0x08 / +0x18 /
// +0x28, counts at +0x0C / +0x1C / +0x2C, random, counts sometimes 0 / 1 / 5, a base sometimes near 0xFFFFFFF0 so base + 12 * count wraps).
// id: high word 0, 1, 2 or random (low word random). p: base_j - 1, base_j, base_j + 12 * count_j - 1, base_j + 12 * count_j for a random table
// j, or random. Full EAX compared (one of the four .data addresses).
#include "lab.h"
#include "../../src/engine/FUN_00404a00.cpp"

namespace {
uint32_t t404a00_p = 0;
uint32_t __fastcall t404a00_S3(void* ecx, void*, uint32_t id) { lab::rec(3, ecx, id); return t404a00_p; }
} // namespace

LAB_TEST(0x00404A00, 161, FUN_00404a00) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00404A00;
    alignas(16) static uint8_t self[0x10];
    alignas(16) static uint8_t sys[0x1710];
    alignas(16) static uint8_t tbl[0x30];
    static lab::MockVT vt;
    vt.set(3, (void*)&t404a00_S3);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    sc.globalPtr(0x006A8C64, sys, sizeof sys);
    static const uint32_t cnts[] = {0u, 1u, 5u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::fill(c.rng, sys + 0x1700, 0x10);
        lab::putp(sys, 0x1708, tbl);
        lab::fill(c.rng, tbl, sizeof tbl);
        for (int j = 0; j < 3; ++j) {
            if (c.rng.below(2) == 0) lab::put32(tbl, 0x0C + 0x10 * j, cnts[c.rng.below(3)]);
            if (c.rng.below(8) == 0) lab::put32(tbl, 0x08 + 0x10 * j, 0xFFFFFFF0u + c.rng.below(16));
        }
        if (c.rng.below(4) == 0) lab::put32(tbl, 0x18, lab::get32(tbl, 0x08));     // overlapping tables
        const uint32_t j = c.rng.below(3);
        const uint32_t base = lab::get32(tbl, 0x08 + 0x10 * j), end = base + 12u * lab::get32(tbl, 0x0C + 0x10 * j);
        switch (c.rng.below(5)) {
            case 0: t404a00_p = base - 1u; break;
            case 1: t404a00_p = base; break;
            case 2: t404a00_p = end - 1u; break;
            case 3: t404a00_p = end; break;
            default: t404a00_p = c.rng.u32(); break;
        }
        static const uint32_t his[] = {0u, 1u, 2u, 3u};
        const uint32_t hi = (c.rng.below(2) == 0) ? his[c.rng.below(4)] : (c.rng.u32() >> 16);
        const uint32_t id = (hi << 16) | (c.rng.u32() & 0xFFFFu);
        void* const edxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, edxv, id); }, [&] { return h2::impl::FUN_00404a00(self, edxv, id); });
    }
}
