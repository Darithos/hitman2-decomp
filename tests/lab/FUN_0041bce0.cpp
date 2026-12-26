// Differential test: FUN_0041bce0 (0x0041BCE0, __thiscall, element argument, RET 4) against the original. The 20-byte record array (this+4, count at this+0xA0C) lives in a block with a margin
// before `this`; the element is one of the records (last one = the "q == count-1" early exit, others = move-last-into-place), or sits 20..39 bytes BELOW this+4 with the count 0 (q = -1 =
// count-1: the early exit with the sign bit set). The record's prev/next links (+0xC / +0x10) are 0 or point at two link blocks. The call 0x0041BCB0 (thiscall, RET 4) is mocked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041bce0.cpp"

LAB_TEST(0x0041BCE0, 110, FUN_0041bce0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041BCE0;
    lab::CallMocks cm;
    cm.mock(0x0041BCB0, (void*)&lab::MockU32<0x0041BCB0, uint32_t>::fn);
    cm.sites({0x0041BCEA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t big[0xA40];
    alignas(16) uint8_t links[2][0x40];
    uint8_t* const self = big + 0x40;
    lab::Scene sc;
    sc.add(big, sizeof big);
    for (auto& l : links) sc.add(l, sizeof l);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, big, sizeof big);
        for (auto& l : links) lab::fill(c.rng, l, sizeof l);
        uint32_t cnt = 1 + c.rng.below(8);
        uint8_t* elem;
        const uint32_t mode = c.rng.below(8);
        if (mode == 0) { cnt = 0; elem = self + 4 - 20 - c.rng.below(20); }
        else if (mode == 1) elem = self + 4 + (cnt - 1) * 20;            // the last record: early exit
        else elem = self + 4 + c.rng.below(cnt + 1) * 20;
        lab::put32(self, 0xA0C, cnt);
        for (int k = 0; k < 2; ++k) { // the copied record's links come from the LAST record: set them for the records we copy
            const uint32_t pick = c.rng.below(3);
            uint8_t* last = self + 4 + (cnt - 1) * 20;
            if (cnt >= 1) {
                lab::put32(last, 0xC, pick == 0 ? 0u : (uint32_t)(uintptr_t)links[0]);
                lab::put32(last, 0x10, c.rng.below(2) ? 0u : (uint32_t)(uintptr_t)links[1]);
            }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, elem); }, [&] { return h2::impl::FUN_0041bce0(self, nullptr, elem); });
    }
}
