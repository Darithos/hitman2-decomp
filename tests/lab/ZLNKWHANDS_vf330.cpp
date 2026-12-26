// Differential test: ZLNKWHANDS_vf330 (0x004818B0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): the byte at engine+0xB98 (engine = [sys+0x98]) is the first test.
// Mocks: x (slot 203 -> one of two result objects or null), the result objects (slots 193 / 194 / 115 AL-only bools with junk upper bits, slot 191 a full random EAX), `this` (slot 329 -> a result
// object or null). The final result is the vf191 EAX, so it is compared in full.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf330.cpp"

LAB_TEST(0x004818B0, 162, ZLNKWHANDS_vf330) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                       // RET 4
    const Fn original = (Fn)0x004818B0;
    alignas(16) uint8_t self[0x40], xo[0x40], resA[0x80], resB[0x80];
    lab::MockVT selfVt, xvt, rvt;
    selfVt.set(329, (void*)&lab::MockPtr<329, void*>::fn);
    xvt.set(203, (void*)&lab::MockPtr<203>::fn);
    rvt.set(193, (void*)&lab::MockBool<193>::fn);
    rvt.set(194, (void*)&lab::MockBool<194>::fn);
    rvt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    rvt.set(191, (void*)&lab::MockU32<191>::fn);
    lab::g_retPtrs.assign({(void*)resA, (void*)resB, (void*)nullptr, (void*)resA});
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(xo, sizeof xo);
    sc.add(resA, sizeof resA);
    sc.add(resB, sizeof resB);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, xo, sizeof xo);
        lab::fill(c.rng, resA, sizeof resA);
        lab::fill(c.rng, resB, sizeof resB);
        sys.fill(c.rng);
        sys.engine[0xB98] = c.rng.below(6) == 0 ? (uint8_t)(1 + c.rng.below(255)) : (uint8_t)0;
        lab::putp(self, 0, selfVt.slot);
        lab::putp(xo, 0, xvt.slot);
        lab::putp(resA, 0, rvt.slot);
        lab::putp(resB, 0, rvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, xo); }, [&] { return h2::impl::ZLNKWHANDS_vf330(self, nullptr, xo); });
    }
    lab::g_retPtrs.clear();
}
