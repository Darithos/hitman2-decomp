// Differential test: ZCubeGridParticles::CalcSubBoxHistoryMask (0x00449580) against the original code. __thiscall, one stack argument (RET 4); EAX = the 27-bit mask.
// 0x00449510 (thiscall, 4 stack args, RET 0x10, mocked at 0x004495DF) returns, per call, null / a1 itself / one of three neighbour records whose byte [+2] has its sign bit set or clear;
// its arguments (id, i-1, j-1, k-1) are logged, so a wrong loop order / argument order shows up; the mask bit of each call is checked through the result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCubeGridParticles_CalcSubBoxHistoryMask.cpp"

LAB_TEST(0x00449580, 201, ZCubeGridParticles_CalcSubBoxHistoryMask) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00449580;
    alignas(16) static uint8_t self[0x40], a1[0x20], rec[3][0x20];
    lab::CallMocks cm;
    cm.mock(0x00449510, (void*)&lab::MockPtr<0x00449510, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004495DF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_retPtrs = {nullptr, a1, rec[0], rec[1], rec[2], nullptr};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    for (auto& r : rec) sc.add(r, sizeof r);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        for (auto& r : rec) lab::fill(c.rng, r, sizeof r);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZCubeGridParticles_CalcSubBoxHistoryMask(self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
