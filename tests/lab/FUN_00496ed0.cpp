// Differential test: FUN_00496ed0 (0x00496ED0, __thiscall, RET 8) against the original code. Global fixture g_pSysInterface (+0x98 = the engine object, ECX of the mocked 0x00424310: 1 stack
// arg, full EAX). The object at this+0x6E is a mock block with a MockVT: slot 71 (3 stack args, RET 0xC) logs its arguments; its memory is a region of the Scene. The word at this+0x72 equals
// the low word of `a` about half of the time. EAX = 0 compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00496ed0.cpp"

LAB_TEST(0x00496ED0, 91, FUN_00496ed0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00496ED0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00496EEE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x6E, obj);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        if (c.rng.below(2) == 0) { const uint16_t w = static_cast<uint16_t>(a); std::memcpy(self + 0x72, &w, 2); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_00496ed0(self, nullptr, a, b); });
    }
}
