// Differential test: FUN_0049ae80 (0x0049AE80, __thiscall, plain RET) against the original code. g_pSysInterface = lab::SysIf; the object list at [[sys+0x98]+0xAD8] has a mock vtable whose slot 21 (RET 4,
// custom mock: the stack local the argument points at receives the next entry (one of four mock blocks or 0: the walk ends at random); the pointer itself is never logged). The entries' +0x54
// pointer is null in some cases and otherwise leads to a block whose +0xC pointer leads to a block with the flag dword at +0x23 (from a pool containing 0x00200012 / 0x00200002 and the
// tested bits). 0x005BC450 (thiscall RET 4, site 0x0049AED1): ECX = the entry, argument = the zero-extended flag byte. EAX = [g_pSysInterface] on every path (compared in full); the
// mirror byte at engine+0xB99 is in the post-state.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049ae80.cpp"

namespace {
uint8_t* g_FUN_0049ae80_el[4];
uint32_t __fastcall FUN_0049ae80_V21(void* self, void*, uint32_t* it) {
    lab::rec(21, self);
    const uint32_t r = lab::ret32();
    *it = (r % 3u == 0u) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_FUN_0049ae80_el[(r >> 8) & 3u]));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0049AE80, 145, FUN_0049ae80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0049AE80;
    lab::CallMocks cm;
    cm.mock(0x005BC450, (void*)&lab::MockU32<0x005BC450, uint32_t>::fn);
    cm.sites({0x0049AED1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t lst[0x40];
    alignas(16) uint8_t el[4][0x80];
    alignas(16) uint8_t wk[4][0x40];
    alignas(16) uint8_t dd[4][0x80];
    for (int k = 0; k < 4; ++k) g_FUN_0049ae80_el[k] = el[k];
    lab::MockVT lvt;
    lvt.set(21, (void*)&FUN_0049ae80_V21);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lst, sizeof lst);
    for (int k = 0; k < 4; ++k) { sc.add(el[k], sizeof el[k]); sc.add(wk[k], sizeof wk[k]); sc.add(dd[k], sizeof dd[k]); }
    sys.declare(sc);
    static const uint32_t pool[8] = {0x00200012u, 0x00200002u, 0x00800000u, 0x00400000u, 0x00C00000u, 0u, 0xFFFFFFFFu, 0x00200012u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lst, sizeof lst);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0xAD8, lst);
        lab::putp(lst, 0, lvt.slot);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, el[k], sizeof el[k]);
            lab::fill(c.rng, wk[k], sizeof wk[k]);
            lab::fill(c.rng, dd[k], sizeof dd[k]);
            lab::putp(el[k], 0x54, (c.rng.below(4) == 0) ? nullptr : static_cast<void*>(wk[k]));
            lab::putp(wk[k], 0xC, dd[k]);
            lab::put32(dd[k], 0x23, pool[c.rng.below(8)]);
        }
        lab::put32(lst, 8, (c.rng.below(5) == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(el[c.rng.below(4)])));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0049ae80(self, nullptr); });
    }
}
