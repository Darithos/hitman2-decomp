// Differential test: FUN_005312b0 (0x005312B0, TRUE register convention: ECX = name, EDX = length (0 = compute strlen+1), no stack argument, plain RET) against the original code. g_pSysInterface
// (lab::SysIf) + 0x1708 -> a table of 16-byte records {+0 id base, +8 -> array of 12-byte entries {char* name, ...}} that ends at the first record whose +8 is 0; the entry arrays end when the next
// entry's name pointer is 0. Names are short strings over {a,b} so that lengths collide with the searched length; 0x00619100 (__cdecl, 3 arguments name / str / len, mocked at site 0x00531319) logs its
// arguments and returns 0 (a hit) about 1/3 of the time. The length argument is 0 (strlen+1 computed by the repne scasb), the matching value (strlen+1), or random small. Result (full EAX): -1 or
// (id + index) | 0x420000. Counts of records 0..3 and of entries 0..3 per record; the first record's array may start with a null name.
// LIMIT: 0x00619100 itself (the name comparison) is not run.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005312b0.cpp"

namespace {
uint32_t __cdecl k12b0_Cmp(uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x00619100, nullptr, a, b, c);
    const uint32_t v = lab::ret32();
    return (v % 3) == 0 ? 0u : v | 1u;
}
} // namespace

LAB_TEST(0x005312B0, 218, FUN_005312b0) {
    typedef uint32_t(__fastcall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005312B0;
    lab::CallMocks cm;
    cm.mock(0x00619100, (void*)&k12b0_Cmp);
    cm.sites({0x00531319});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) uint8_t table[0x80];
    alignas(16) uint8_t arrs[4][0x40];
    alignas(16) uint8_t strs[8][8];
    alignas(16) uint8_t searched[8];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(table, sizeof table);
    for (auto& a : arrs) sc.add(a, sizeof a);
    for (auto& s : strs) sc.add(s, sizeof s);
    sc.add(searched, sizeof searched);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, table, sizeof table);
        for (auto& a : arrs) lab::fill(c.rng, a, sizeof a);
        auto mkstr = [&](uint8_t* s) { const uint32_t n = c.rng.below(5); for (uint32_t k = 0; k < n; ++k) s[k] = (uint8_t)('a' + c.rng.below(2)); s[n] = 0; for (uint32_t k = n + 1; k < 8; ++k) s[k] = (uint8_t)c.rng.u32(); };
        for (auto& s : strs) mkstr(s);
        mkstr(searched);
        lab::putp(sys.blk, 0x1708, table);
        const uint32_t nOuter = c.rng.below(4);                                  // 0..3 records with an array, then a record with +8 = 0
        for (uint32_t r = 0; r < 4; ++r) {
            lab::put32(table, r * 16 + 0, c.rng.u32() & 0x3FFFu);
            if (r < nOuter) lab::putp(table, r * 16 + 8, arrs[r]); else lab::put32(table, r * 16 + 8, 0);
        }
        for (uint32_t r = 0; r < 4; ++r) {
            const uint32_t m = c.rng.below(4);                                   // entries 0..3, then a null name pointer
            for (uint32_t e = 0; e < 5; ++e) {
                if (e < m) lab::putp(arrs[r], e * 12, strs[c.rng.below(8)]); else lab::put32(arrs[r], e * 12, 0);
            }
        }
        uint32_t len = 0;
        const uint32_t mode = c.rng.below(3);
        uint32_t sl = 0; while (searched[sl]) ++sl;
        if (mode == 1) len = sl + 1; else if (mode == 2) len = c.rng.below(6);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(searched, len); }, [&] { return h2::impl::FUN_005312b0(searched, len); });
    }
}
