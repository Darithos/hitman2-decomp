// Differential test: FUN_00457c70 (0x00457C70, __thiscall, one stack argument, RET 4) against the original code. [this+0x14] is zero a third of the time (then g_pSysInterface+0x38 is
// used: the global fixture of tests/lab/sysif.h) and non-zero otherwise; the output slot `out` is a separate block, and sometimes it ALIASES this+0x14 (the original reads before it
// writes). EAX = out is compared in full; the written dword is part of the post-state.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00457c70.cpp"

LAB_TEST(0x00457C70, 24, FUN_00457c70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00457C70;
    alignas(16) uint8_t self[0x40], out[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        sys.fill(c.rng);
        if (c.rng.below(3) == 0) lab::put32(self, 0x14, 0);
        else if (lab::get32(self, 0x14) == 0) lab::put32(self, 0x14, 1);
        void* const o = (c.rng.below(5) == 0) ? (void*)(self + 0x14) : (void*)(out + 4 * c.rng.below(4));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o); }, [&] { return h2::impl::FUN_00457c70(self, nullptr, o); });
    }
}
