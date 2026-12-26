// Differential test: FUN_005bb0a0 (0x005BB0A0), __thiscall, one stack argument (RET 4), entryEax on the key==0 path (lab::EaxThunk). Global fixture g_pSysInterface (sysif.h): chain
// [[0x006643D8]] -> [+0x98] -> [+4] = mgr, whose slot 19 is a naked mock (plain RET, no stack argument) logging ECX / the entry EAX / EDX and returning a random full EAX (it reaches
// no result: the original overwrites EAX with the imul). The key is 0 a quarter of the time; otherwise random, with values near the mock result too.
//   LIMIT: the real slot-19 target is mocked (as for FUN_005bb070).
#include "lab.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005bb0a0.cpp"

namespace {
uint32_t __cdecl H19(void* ecxv, uint32_t eaxIn, uint32_t edxv) {
    lab::rec(19, ecxv, eaxIn, edxv);
    return lab::ret32();
}
__declspec(naked) void M19() {
    __asm {
        push edx
        push eax
        push ecx
        call H19
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x005BB0A0, 76, FUN_005bb0a0) {
    lab::EaxThunk th(0x005BB0A0);
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = th.as<Fn>();
    lab::MockVT mvt;
    mvt.set(19, (void*)&M19);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t mgr[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(sys.engine, 4, mgr);
        int32_t key = (int32_t)c.rng.u32();
        if (c.rng.below(4) == 0) key = 0;
        else if (c.rng.below(3) == 0) key = (int32_t)(c.rng.u32() % 200000u) - 50000;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005bb0a0(self, k, key); });
    }
}
