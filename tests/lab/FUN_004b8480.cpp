// Differential test: FUN_004b8480 (0x004B8480) against the original code. __thiscall(this, msg, unused), RET 8. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x18A0
// holds `mgr` whose +0x18 holds `obj` (a mock object with vtable slot 46, TWO stack arguments, RET 8: the first is [[this+0x6E]+8], the second this+0x76). Only the LOW WORD of `msg` is
// compared with 0x401 (the high word is random, and the neighbours of 0x401 are driven). EAX = 0 is compared in full; the vcall log shows the receiver and both arguments.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_004b8480.cpp"

LAB_TEST(0x004B8480, 51, FUN_004b8480) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B8480;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t p6e[0x40];
    alignas(16) uint8_t mgr[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT objVt;
    objVt.set(46, (void*)&lab::MockU32<46, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p6e, sizeof p6e);
    sc.add(mgr, sizeof mgr);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p6e, sizeof p6e);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(self, 0x6E, p6e);
        lab::putp(sys.blk, 0x18A0, mgr);
        lab::putp(mgr, 0x18, obj);
        lab::putp(obj, 0, objVt.slot);
        uint32_t msg;
        switch (c.rng.below(6)) {
            case 0: msg = 0x401u; break;
            case 1: msg = (c.rng.u32() & 0xFFFF0000u) | 0x401u; break;
            case 2: msg = 0x400u; break;
            case 3: msg = 0x402u; break;
            case 4: msg = 0x401u ^ (1u << c.rng.below(16)); break;
            default: msg = c.rng.u32(); break;
        }
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg, unused); }, [&] { return h2::impl::FUN_004b8480(self, nullptr, msg, unused); });
    }
}
