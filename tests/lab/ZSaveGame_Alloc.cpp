// Differential test: ZSaveGame_Alloc (0x0042AC70) against the original code. Lab v2: both direct callees are mocked:
//   0x005B07F0  __thiscall (ECX = this+4), 2 stack args (size + 4, 1), returns the block (a pointer into test memory, the original stores the size header there)
//   0x004DFA10  __cdecl, one stack arg, the caller pops it (the global allocator)
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSaveGame_Alloc.cpp"

namespace {
uint32_t __cdecl GlobalAllocMock(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042AC70, 48, ZSaveGame_Alloc) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042AC70;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t blk[4][0x20];                                             // blocks the heap mock can return; the header store lands here
    lab::g_retPtrs = {blk[0], blk[1], blk[2], blk[3]};
    lab::CallMocks cm;
    cm.mock(0x005B07F0, (void*)&lab::MockPtr<0x005B07F0, uint32_t, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&GlobalAllocMock);
    cm.sites({0x0042AC82, 0x0042AC95});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& b : blk) sc.add(b, sizeof b);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& b : blk) lab::fill(c.rng, b, sizeof b);
        if (c.rng.below(3) == 0) lab::put32(self, 4, 0);                           // no heap object: the global allocator path
        static const uint32_t special[] = {0u, 1u, 3u, 4u, 0xFFFFFFFBu, 0xFFFFFFFCu, 0xFFFFFFFFu, 0x7FFFFFFCu, 0x80000000u};
        const uint32_t size = (c.rng.below(3) == 0) ? special[c.rng.below(sizeof special / sizeof special[0])] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, size); }, [&] { return h2::impl::ZSaveGame_Alloc(self, nullptr, size); });
    }
    lab::g_retPtrs.clear();
}
