// Differential test: FUN_004d0830 (0x004D0830) against the original code. Global fixture: g_pSysInterface (0x006A8C64) points at a mock block whose +0x98 holds the engine object (only passed as
// ECX; the original re-reads the global in every iteration). `this` is an interior pointer (outer + 0x72); [this-4] points at an outer block whose +0x50 starts a list of up to 3 nodes linked
// through +0x60 (empty in some cases: EAX = the outer pointer then). Mocked at their call sites: 0x00424300 (__thiscall, one stack argument = the node, 0x004D0850) and 0x004CE6A0 (__thiscall,
// RET 8: a1 and the first result, ECX = this, 0x004D0859). EAX (the last result, or the outer pointer) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d0830.cpp"

LAB_TEST(0x004D0830, 59, FUN_004d0830) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D0830;
    lab::CallMocks cm;
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.mock(0x004CE6A0, (void*)&lab::MockU32<0x004CE6A0, uint32_t, uint32_t>::fn);
    cm.sites({0x004D0850, 0x004D0859});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x100];
    alignas(16) uint8_t outer[0x80];
    alignas(16) uint8_t node[3][0x70];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.add(outer, sizeof outer);
    for (auto& n : node) sc.add(n, sizeof n);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, outer, sizeof outer);
        for (auto& n : node) lab::fill(c.rng, n, sizeof n);
        sys.fill(c.rng);
        void* const self = blk + 0x72;
        lab::putp(blk, 0x72 - 4, outer);                   // [this-4] = the outer object
        const unsigned len = c.rng.below(4);                // 0..3 nodes
        lab::putp(outer, 0x50, len ? (void*)node[0] : nullptr);
        for (unsigned k = 0; k < 3; ++k) lab::putp(node[k], 0x60, (k + 1 < len) ? (void*)node[k + 1] : nullptr);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_004d0830(self, nullptr, a1); });
    }
}
