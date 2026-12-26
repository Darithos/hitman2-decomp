// Differential test: SSaveDataHeader_AddData (0x0042AB20, __thiscall, pos + src + count, RET 0xC) against the original code. Chain of 0x1388-byte chunks (next pointer at +0, allocator owner at
// +4, data at +8); pos skips whole chunks, count spills over chunk ends. The allocator 0x0042AC70 (thiscall, one stack argument, RET 4) is mocked (returns one of the spare chunks) and the helper
// 0x0042C120 (register convention: ECX = new chunk, EDX = owner re-read from [chunk+4]; a __fastcall mock that logs BOTH registers). Existing chunks are chained about half of the time.
// EAX = the remaining count at the last copy, compared in full; every chunk and the source are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/SSaveDataHeader_AddData.cpp"

namespace {
uint32_t __fastcall SdHelper(void* ecx, void* edx) {
    lab::rec(0x0042C120, ecx, edx);
    return lab::ret32();
}
}

LAB_TEST(0x0042AB20, 188, SSaveDataHeader_AddData) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const uint8_t*, uint32_t);
    const Fn original = (Fn)0x0042AB20;
    static uint8_t chunks[7][0x1400];
    static uint8_t srcBlk[0x2400];
    lab::Scene sc;
    for (auto& ch : chunks) sc.add(ch, sizeof ch);
    sc.add(srcBlk, sizeof srcBlk);
    lab::CallMocks cm;
    cm.mock(0x0042AC70, (void*)&lab::MockPtr<0x0042AC70, uint32_t>::fn);
    cm.mock(0x0042C120, (void*)&SdHelper);
    cm.sites({0x0042AB45, 0x0042AB51, 0x0042ABAF, 0x0042ABBB});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_retPtrs.assign({chunks[4], chunks[5], chunks[6], chunks[5]});
    for (int i = 0; i < 5000; ++i) {
        for (auto& ch : chunks) lab::fill(c.rng, ch, 0x40);                       // headers; the data areas are filled once below (cheaper) and keep their previous content
        if ((i & 63) == 0) for (auto& ch : chunks) lab::fill(c.rng, ch, sizeof ch);
        lab::fill(c.rng, srcBlk, 0x400);
        if ((i & 63) == 0) lab::fill(c.rng, srcBlk, sizeof srcBlk);
        // chain: chunk0 -> chunk1 -> chunk2 -> chunk3 where present (the rest are 0 = allocate)
        const uint32_t have = c.rng.below(4);                                      // number of existing links 0..3
        for (uint32_t k = 0; k < 4; ++k) lab::putp(chunks[k], 0, k < have ? (void*)chunks[k + 1] : nullptr);
        for (uint32_t k = 4; k < 7; ++k) lab::putp(chunks[k], 0, nullptr);
        const uint32_t pos = c.rng.below(5) == 0 ? c.rng.below(0x1388) : c.rng.below(2 * 0x1388 + 0x400);
        const uint32_t cnt = c.rng.below(6) == 0 ? c.rng.below(0x20) : c.rng.below(0x1388 + 0x500);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(chunks[0], pos, srcBlk, cnt); }, [&] { return h2::impl::SSaveDataHeader_AddData(chunks[0], nullptr, pos, srcBlk, cnt); });
    }
    lab::g_retPtrs.clear();
}
