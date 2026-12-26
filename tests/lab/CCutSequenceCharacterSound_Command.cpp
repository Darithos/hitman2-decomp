// Differential test: CCutSequenceCharacterSound_Command (0x004966F0), __thiscall, RET 8 (a1 = command id in the low word, a2 unused), EAX = 0 always. Direct callees mocked: 0x004242C0 (__thiscall,
// RET 4, ECX = [g_pSysInterface+0x98], site 0x00496743), 0x00454440 (__thiscall, plain RET, 0x00496750), 0x00454420 (cdecl, one stack argument, 0x00496756). Virtual slot 40 (no argument) of `this`
// is mocked. g_pSysInterface (0x006A8C64) is a pointer fixture (lab::SysIf). The two compare words are unaligned (+0x9C, +0x9A): the test drives id == +0x9C, id == +0x9A, both, neither,
// with the byte flags +0x1AE / +0x1AC both set and clear.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequenceCharacterSound_Command.cpp"

namespace {
uint32_t __cdecl ssf66F0_Delete(uint32_t obj) { lab::rec(0x00454420, nullptr, obj); return lab::ret32(); }
} // namespace

LAB_TEST(0x004966F0, 127, CCutSequenceCharacterSound_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004966F0;
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&lab::MockZ<0x004242C0, uint32_t>::fn);
    cm.mock(0x00454440, (void*)&lab::MockU32<0x00454440>::fn);
    cm.mock(0x00454420, (void*)&ssf66F0_Delete);
    cm.sites({0x00496743, 0x00496750, 0x00496756});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(40, (void*)&lab::MockU32<40>::fn);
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
        const uint16_t id = (uint16_t)a1, other = (uint16_t)(a1 + 1 + c.rng.below(100));
        const uint32_t k = c.rng.below(6);
        const uint16_t w9c = (k == 0 || k == 1) ? id : other;       // id == +0x9C: +0x1AC is cleared first
        const uint16_t w9a = (k == 1 || k >= 3) ? id : other;       // id == +0x9A: the release path
        std::memcpy(self + 0x9C, &w9c, 2);
        std::memcpy(self + 0x9A, &w9a, 2);
        self[0x1AE] = (c.rng.below(3) == 0) ? 0 : (uint8_t)(1 + c.rng.below(255));
        self[0x1AC] = (c.rng.below(3) == 0) ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CCutSequenceCharacterSound_Command(self, nullptr, a1, a2); });
    }
}
