// Differential test: FUN_00428d00 (0x00428D00, __thiscall, one pointer argument, RET 4) against the original code. The allocator 0x004DFA10 (cdecl, one argument, RET 0, no ECX) is mocked and
// returns one of two destination blocks. src holds the two offsets (+0x20 / +0x24; 0 or a valid offset) and the two counted blocks (n * 12 bytes / n * 8 bytes); the original copies them with
// rep movsd. EAX = byte count of the last copied block or 0, compared in full; both destination blocks and `this` are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428d00.cpp"

namespace {
void* __cdecl Fd00Alloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return lab::retPtr();
}
} // namespace

LAB_TEST(0x00428D00, 154, FUN_00428d00) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00428D00;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t src[0x140];
    alignas(16) uint8_t dstA[0x80];
    alignas(16) uint8_t dstB[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(dstA, sizeof dstA);
    sc.add(dstB, sizeof dstB);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&Fd00Alloc);
    cm.sites({0x00428D2F, 0x00428D6A});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_retPtrs.assign({dstA, dstB});
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, dstA, sizeof dstA);
        lab::fill(c.rng, dstB, sizeof dstB);
        const uint32_t o1 = c.rng.below(4) == 0 ? 0u : 0x30u;
        const uint32_t o2 = c.rng.below(4) == 0 ? 0u : 0xC0u;
        lab::put32(src, 0x20, o1);
        lab::put32(src, 0x24, o2);
        if (o1) lab::put32(src, o1, c.rng.below(6));                 // 0..5 records of 12 bytes (0 -> an empty block, still allocated)
        if (o2) lab::put32(src, o2, c.rng.below(7));                 // 0..6 records of 8 bytes
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::FUN_00428d00(self, nullptr, src); });
    }
    lab::g_retPtrs.clear();
}
