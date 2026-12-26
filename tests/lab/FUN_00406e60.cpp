// Differential test: FUN_00406e60 (0x00406E60, one stack argument, RET 4, ECX never read) over the table in the object at [g_pSysInterface+0x1708] (lab::SysIf fixture; the table object is a 0x80-byte
// block rebuilt in every iteration: 1..4 groups of 16 bytes {base index, ?, item pointer at +8, ?}, each pointing at a block of 12-byte records {name pointer, ?, ?} ended by a zero name; the
// group list ends at a group whose pointer is 0; the first group's pointer is 0 in an eighth of the cases, a group's first name is 0 in an eighth). The compare 0x00619070 (__cdecl, 2 args,
// plain RET) is mocked: it logs both arguments and returns 0 about one time in five. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00406e60.cpp"

namespace {
uint32_t __cdecl T6E60_M9070(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t r = lab::ret32();
    return (r % 5 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x00406E60, 125, FUN_00406e60) {
    typedef uint32_t(__stdcall * Fn)(const char*);
    const Fn original = (Fn)0x00406E60;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&T6E60_M9070);
    cm.sites({0x00406E98});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t items[5][12 * 5 + 12], tab[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sys.declare(sc);
    sc.add(tab, sizeof tab);
    for (int k = 0; k < 5; ++k) sc.add(items[k], sizeof items[k]);
    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, tab, sizeof tab);
        const int ng = 1 + (int)c.rng.below(4);
        for (int k = 0; k < 8; ++k) lab::put32(tab, 8 + 0x10 * k, 0);
        for (int k = 0; k < ng; ++k) {
            lab::fill(c.rng, items[k], sizeof items[k]);
            const int ni = (int)c.rng.below(5);
            for (int j = 0; j < 5; ++j) lab::put32(items[k], 12 * j, j < ni ? (c.rng.u32() | 1u) : 0u);
            lab::putp(tab, 8 + 0x10 * k, items[k]);
        }
        if (c.rng.below(8) == 0) lab::put32(tab, 8, 0);
        lab::putp(sys.blk, 0x1708, tab);
        const char* name = (const char*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(name); }, [&] { return h2::impl::FUN_00406e60(nullptr, nullptr, name); });
    }
}
