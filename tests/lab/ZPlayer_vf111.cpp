// Differential test: ZPlayer_vf111 (0x0045BEC0) against the original code. Lab v2: all three direct call sites are mocked (tests/lab/callmock.h) and one virtual slot is mocked:
//  * 0x0047C4C0  __thiscall, 1 stack arg                                   * 0x005BBFA0  __thiscall, 2 stack args (0, 1); its result is the function's EAX (full 32 bits compared)
//  * vtable slot 9 (offset 0x24): no args, returns a pointer to one of the test blocks (the original reads its dword at +8)
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf111.cpp"

LAB_TEST(0x0045BEC0, 48, ZPlayer_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                             // RET 4
    const Fn original = (Fn)0x0045BEC0;
    lab::CallMocks cm;
    cm.mock(0x0047C4C0, (void*)&lab::MockU32<0x0047C4C0, void*>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0045BEC8, 0x0045BED4, 0x0045BEE7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockPtr<9>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t other[2][0x40];                                          // what slot 9 may return (besides `self` itself)
    alignas(16) uint8_t argblk[2][0x20];                                         // the stack argument: two different pointers
    lab::g_retPtrs = {self, other[0], other[1]};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other[0], sizeof other[0]);
    sc.add(other[1], sizeof other[1]);
    sc.add(argblk[0], sizeof argblk[0]);
    sc.add(argblk[1], sizeof argblk[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other[0], sizeof other[0]);
        lab::fill(c.rng, other[1], sizeof other[1]);
        lab::fill(c.rng, argblk[0], sizeof argblk[0]);
        lab::fill(c.rng, argblk[1], sizeof argblk[1]);
        lab::putp(self, 0, vt.slot);
        void* const arg = argblk[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); },
                  [&] { return h2::impl::ZPlayer_vf111(self, nullptr, arg); });
    }
    lab::g_retPtrs.clear();
}
