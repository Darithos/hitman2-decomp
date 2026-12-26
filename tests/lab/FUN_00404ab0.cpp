// Differential test: FUN_00404AB0 (0x00404AB0) against the original code. One stack argument (RET 4: the packed id, high word = category, low word = index); ECX is not read; EAX = the entry address or 0 (all 32 bits).
// Fixture: g_pSysInterface (lab::SysIf, pointer global 0x006A8C64) with [sys+0x1708] -> a table of three 0x10-byte descriptors {first id +0, base pointer +8, count +0xC}. Cases cover the four categories (0 / 1 / 2 / 0x42) and
// others, indexes inside / outside the descriptor ranges (signed compares: negative `first` / count values included), counts zero / negative / large (the original's search loop runs 0 .. count - 1: counts are kept small so the loop stays short).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00404ab0.cpp"

namespace {
alignas(16) uint8_t Tcr_tbl[0x40];
} // namespace

LAB_TEST(0x00404AB0, 214, FUN_00404ab0) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x00404AB0;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(Tcr_tbl, sizeof Tcr_tbl);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, Tcr_tbl, sizeof Tcr_tbl);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x1708, Tcr_tbl);
        for (int k = 0; k < 3; ++k) {
            const int32_t first = static_cast<int32_t>(c.rng.below(60)) - (c.rng.below(6) == 0 ? 80 : 0);
            lab::put32(Tcr_tbl, 0x10 * k + 0, static_cast<uint32_t>(first));
            const uint32_t sel = c.rng.below(8);
            const int32_t cnt = sel == 0 ? 0 : sel == 1 ? -static_cast<int32_t>(c.rng.below(5)) : static_cast<int32_t>(c.rng.below(40));
            lab::put32(Tcr_tbl, 0x10 * k + 0xC, static_cast<uint32_t>(cnt));
        }
        const uint32_t sel = c.rng.below(8);
        const uint32_t cat = sel < 2 ? 0u : sel < 4 ? 1u : sel < 5 ? 2u : sel < 7 ? 0x42u : c.rng.below(0x100);
        uint32_t idx = c.rng.below(80);
        // Wide indexes only for categories 0 / 1 / 2 (loop bounded by the small descriptor count): in the generic path count = a1 >= idx and the
        // original loops idx times (up to 0xFFFF single-stepped iterations per case: the host hung at the integration rerun 2026-12-10).
        if (cat <= 2 && c.rng.below(6) == 0) idx = c.rng.below(0x10000);
        const uint32_t a1 = (cat << 16) | idx;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1); }, [&] { return h2::impl::FUN_00404ab0(nullptr, nullptr, a1); });
    }
}
