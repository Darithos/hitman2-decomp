// Differential test: CCutSequenceSoundStartStop_Command (0x004953C0), __thiscall, RET 8 (a1 = command id in the low word, a2 unused), EAX = 0 always. Direct callees mocked: 0x004242C0 (__thiscall,
// RET 4, ECX = [g_pSysInterface+0x98], sites 0x004953EF), 0x00454440 (__thiscall, plain RET, 0x004953FC), 0x00454420 (cdecl, one stack argument, 0x00495402). Virtual slots 40 (no argument) and 23
// (0x10, 0) of `this` are mocked. g_pSysInterface (0x006A8C64) is a pointer fixture (lab::SysIf).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequenceSoundStartStop_Command.cpp"

namespace {
uint32_t __cdecl ssf53C0_Delete(uint32_t obj) { lab::rec(0x00454420, nullptr, obj); return lab::ret32(); }
} // namespace

LAB_TEST(0x004953C0, 112, CCutSequenceSoundStartStop_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004953C0;
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&lab::MockZ<0x004242C0, uint32_t>::fn);
    cm.mock(0x00454440, (void*)&lab::MockU32<0x00454440>::fn);
    cm.mock(0x00454420, (void*)&ssf53C0_Delete);
    cm.sites({0x004953EF, 0x004953FC, 0x00495402});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(40, (void*)&lab::MockU32<40>::fn);
    vt.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x200];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const uint32_t k = c.rng.below(8);
        if (k < 5) { const uint16_t w = (uint16_t)a1; std::memcpy(self + 0x13F, &w, 2); }           // the id matches (unaligned word)
        else if (k == 5) { const uint16_t w = (uint16_t)(a1 + 1); std::memcpy(self + 0x13F, &w, 2); } // off by one
        if (c.rng.below(4) == 0) self[0xAE] = 0;                                                      // the flag byte clear
        else if (c.rng.below(2) == 0) self[0xAE] = 1;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CCutSequenceSoundStartStop_Command(self, nullptr, a1, a2); });
    }
}
