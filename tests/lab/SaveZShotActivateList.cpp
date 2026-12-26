// Differential test: SaveZShotActivateList (0x0041C2B0) against the original code. Lab v2: the two direct calls to 0x0042BDC0 are mocked, slot 4 is a vtable mock that logs the
// ADDRESS and the contents (by value) of the 0x20-byte global block 0x006A8350. Global fixtures: 0x006A8348 / 0x006A834C (dwords read) and the block 0x006A8350 (0x20 bytes).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/SaveZShotActivateList.cpp"

LAB_TEST(0x0041C2B0, 45, SaveZShotActivateList) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x0041C2B0;
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockPtrBytesOut<4>::fn);                         // (pointer, count): logs the pointer, the count and the first bytes behind it
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);   // __thiscall, 1 stack arg, returns EAX
    cm.sites({0x0041C2C8, 0x0041C2D6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t save[0x20];
    lab::Scene sc;
    sc.add(save, sizeof save);
    sc.global(0x006A8348, 8);                                               // the two dwords at 0x6A8348 / 0x6A834C
    sc.global(0x006A8350, 0x20);                                            // the block passed by address
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, save, sizeof save);
        lab::putp(save, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(save); }, [&] { return h2::impl::SaveZShotActivateList(save, nullptr); });
    }
}
