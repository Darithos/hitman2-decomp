// Differential test: CCheckVisible_AddSeerObject (0x0048E9A0, __thiscall, two stack arguments (seer, object), RET 8). Global g_pSysInterface (pointer fixture; the dword at sys+0x38 is random, so the
// 64-bit multiply and the arithmetic shifts see positive and negative values). No call is mocked: 0x005A2380 (__allmul-style, RET 0x10) and 0x005A2350 (__allshr-style, CL = 10, EDX:EAX) are pure
// CRT helpers and run for real on both sides. The status word of the (seer, object) pair has bit 15 set about half of the time (early exit: EAX = idx), otherwise the full path. EAX compared in full.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/CCheckVisible_AddSeerObject.cpp"

LAB_TEST(0x0048E9A0, 107, CCheckVisible_AddSeerObject) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0048E9A0;
    alignas(16) uint8_t self[0x1000];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t seer = c.rng.below(4), object = c.rng.below(0xD8);
        const uint32_t idx = seer * 0xD8 + object;
        uint16_t w = static_cast<uint16_t>(c.rng.u32());
        if (c.rng.coin()) w |= 0x8000; else w &= 0x7FFF;
        memcpy(self + 0x6DE + idx * 2, &w, 2);
        switch (c.rng.below(4)) {                                   // boundary values of the time dword
            case 0: lab::put32(sys.blk, 0x38, 0); break;
            case 1: lab::put32(sys.blk, 0x38, 0x80000000u); break;
            case 2: lab::put32(sys.blk, 0x38, 0xFFFFFFFFu); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, seer, object); }, [&] { return h2::impl::CCheckVisible_AddSeerObject(self, nullptr, seer, object); });
    }
}
