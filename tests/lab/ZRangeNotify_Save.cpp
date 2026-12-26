// Differential test: ZRangeNotify_Save (0x004A0220, __thiscall, one stack argument = the stream, RET 4) against the original code. Direct callees mocked: the three
// ZSaveGame operator<< (0x0042BDC0 int, 0x0042BD80 short, 0x0042BE00 bool; one stack arg, RET 4) and 0x004A0C80 (ZRangeHalfingList::Save: ECX = node, one stack arg =
// the stream, RET 4). The list at this+0xA6 holds 0..4 node pointers (count at this+0x96; 0 drives the skipped loop, the original's do-while uses `!=`), the single node at
// this+0xA2 is saved last. EAX = AL 1 over the EAX of the last 0x004A0C80 call.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZRangeNotify_Save.cpp"

LAB_TEST(0x004A0220, 293, ZRangeNotify_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A0220;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x004A0C80, (void*)&lab::MockU32<0x004A0C80, void*>::fn);
    cm.sites({0x004A0238, 0x004A0243, 0x004A0251, 0x004A0262, 0x004A0270, 0x004A027E, 0x004A028C, 0x004A029A, 0x004A02A8, 0x004A02B9,
              0x004A02CA, 0x004A02DB, 0x004A02EB, 0x004A02FB, 0x004A0306, 0x004A0321, 0x004A0338});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    alignas(16) uint8_t arr[8 * 4];
    alignas(16) uint8_t nodes[6][16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (int k = 0; k < 6; ++k) sc.add(nodes[k], sizeof nodes[k]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        for (int k = 0; k < 6; ++k) lab::fill(c.rng, nodes[k], sizeof nodes[k]);
        const int n = (i % 6 == 0) ? 0 : 1 + (int)c.rng.below(4);
        const uint32_t cnt = (uint32_t)n;
        std::memcpy(self + 0x96, &cnt, 4);
        for (int k = 0; k < 6; ++k) lab::putp(arr, 4 * k, nodes[k]);
        lab::putp(self, 0xA6, arr);
        lab::putp(self, 0xA2, nodes[5]);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZRangeNotify_Save(self, nullptr, stream); });
    }
}
