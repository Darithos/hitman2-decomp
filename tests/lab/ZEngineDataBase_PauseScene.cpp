// Differential test: ZEngineDataBase_PauseScene (0x0041D0A0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) points into the SAME arena as `this`,
// so the "this+0xB9D aliases sys+0x28" path can be driven. EAX is compared in full (entry-EAX on the early path: lab::EaxThunk).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_PauseScene.cpp"

LAB_TEST(0x0041D0A0, 73, ZEngineDataBase_PauseScene) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0041D0A0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t arena[0x1100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const bool alias = c.rng.below(4) == 0;
        const size_t sysOff = alias ? 0xC00 : 0x1000;
        const size_t selfOff = alias ? sysOff + 0x28 - 0xB9D : 0x10;      // alias: this+0xB9D == sys+0x28
        uint8_t* const self = arena + selfOff;
        sc.globalPtr(0x006A8C64, arena + sysOff, 0);                       // inside the arena region already
        const uint8_t b = c.rng.below(3) == 0 ? 0 : c.rng.below(3) == 0 ? 1 : (uint8_t)c.rng.u32();
        if (c.rng.below(3) == 0) self[0xB9C] = b;                          // old == new: the early return
        const uint32_t arg = (c.rng.u32() & 0xFFFFFF00u) | b;              // junk above the low byte: only the byte counts
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZEngineDataBase_PauseScene(self, k, arg); });
    }
}
