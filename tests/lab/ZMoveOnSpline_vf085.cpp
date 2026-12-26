// Differential test: ZMoveOnSpline_vf085 (0x00592970) against the original code. Direct calls 0x00404C80 (site 0x00592973), 0x005971F0 (0x0059297B), 0x00597200 (0x00592987) and the
// tail jump 0x00592F50 (E9 site 0x005929B7) are mocked; virtual slots 178, 196, 188, 198 ([vt+0x2C8/0x310/0x2F0/0x318]) are vtable mocks.
//   The 0x005971F0 mock returns a random EAX whose AL is zero about half of the time (the early-return path must hand back that EAX with all 32 bits: bits 8..31 are random); the
//   mock of 0x00592F50 returns a random full EAX that must come back unchanged. ECX of every mock is logged (this->0x5c for the two helper calls, this otherwise); this->0x5c is a random dword.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZMoveOnSpline_vf085.cpp"

namespace {
uint32_t __fastcall M5971F0(void* self, void*) {
    lab::rec(0x005971F0, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : (r & 0xFFFFFF00u);
}
} // namespace

LAB_TEST(0x00592970, 78, ZMoveOnSpline_vf085) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00592970;
    lab::MockVT vt;
    vt.set(0x2c8 / 4, (void*)&lab::MockU32<0x2c8 / 4>::fn);
    vt.set(0x310 / 4, (void*)&lab::MockU32<0x310 / 4>::fn);
    vt.set(0x2f0 / 4, (void*)&lab::MockU32<0x2f0 / 4>::fn);
    vt.set(0x318 / 4, (void*)&lab::MockU32<0x318 / 4>::fn);
    lab::CallMocks cm;
    cm.mock(0x00404C80, (void*)&lab::MockVoid<0x00404C80>::fn);
    cm.mock(0x005971F0, (void*)&M5971F0);
    cm.mock(0x00597200, (void*)&lab::MockU32<0x00597200>::fn);
    cm.mock(0x00592F50, (void*)&lab::MockU32<0x00592F50>::fn);
    cm.sites({0x00592973, 0x0059297B, 0x00592987, 0x005929B7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMoveOnSpline_vf085(self, nullptr); });
    }
}
