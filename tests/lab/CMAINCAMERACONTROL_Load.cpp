// Differential test: CMAINCAMERACONTROL_Load (0x004C6730, __thiscall(stream), RET 4) against the original code. Direct stream callees mocked (thiscall, ECX = stream, ONE stack argument = a
// destination inside this, RET 4; each logs the pointer and writes scripted bytes through it so a wrong destination shows in the post-state): 0x0042BDE0 (4 bytes), 0x0042BE20 (1),
// 0x0042BDA0 (2), 0x0042C010 (8). Stream slot 6 (two stack args) and the config object [g_pSysInterface+0x1704] slot 3 (three stack args) via MockVT; 0x004C61C0 (plain-RET thiscall, no args,
// random EAX). g_pSysInterface = lab::SysIf. EAX compared in full ((0x004C61C0's EAX & ~0xFF) | 1).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CMAINCAMERACONTROL_Load.cpp"

namespace {
template <uint32_t ADDR, int N>
uint32_t __fastcall k6730_W(void* self, void*, void* p) {
    lab::rec(ADDR, self, (uint32_t)(uintptr_t)p);
    for (int k = 0; k < N; ++k) ((uint8_t*)p)[k] = (uint8_t)lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x004C6730, 336, CMAINCAMERACONTROL_Load) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004C6730;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&k6730_W<0x0042BDE0, 4>);
    cm.mock(0x0042BE20, (void*)&k6730_W<0x0042BE20, 1>);
    cm.mock(0x0042BDA0, (void*)&k6730_W<0x0042BDA0, 2>);
    cm.mock(0x0042C010, (void*)&k6730_W<0x0042C010, 8>);
    cm.mock(0x004C61C0, (void*)&lab::MockU32<0x004C61C0>::fn);
    cm.sites({0x004C6747, 0x004C6752, 0x004C675D, 0x004C6778, 0x004C6786, 0x004C6794, 0x004C67A2, 0x004C67BA, 0x004C67C8, 0x004C67D6,
              0x004C67E4, 0x004C67F2, 0x004C6800, 0x004C680E, 0x004C681C, 0x004C682A, 0x004C6838, 0x004C6846, 0x004C6874});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x190], stream[0x20], cfg[0x20];
    lab::MockVT vtS, vtC;
    vtS.set(6, (void*)&lab::MockU32<6, uint32_t, uint32_t>::fn);
    vtC.set(3, (void*)&lab::MockU32<3, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(stream, sizeof stream); sc.add(cfg, sizeof cfg);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, stream, sizeof stream); lab::fill(c.rng, cfg, sizeof cfg);
        lab::putp(stream, 0, vtS.slot); lab::putp(cfg, 0, vtC.slot);
        lab::putp(sys.blk, 0x1704, cfg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, stream); }, [&] { return h2::impl::CMAINCAMERACONTROL_Load(self, nullptr, stream); });
    }
}
