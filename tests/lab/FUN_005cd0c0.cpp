// Differential test: FUN_005cd0c0 (0x005CD0C0, a __cdecl 16-byte aligned allocation). The global pointer 0x006A8C58 (through the .rdata cell 0x006643CC) is either an allocator object whose vtable
// slot 1 takes the size (RET 4: MockPtr in a MockVT, the real target 0x0041B310 is `RET 4`), or null, which calls the CRT malloc 0x005A0D7B (__cdecl, one argument; mocked at its call site)
// with `size+16 & 0x1FFFFFFF`. Both mocks return pointers into a heap block (several alignments modulo 16) so that the store of the raw pointer at `aligned-4` lands in the compared block.
// EAX (the aligned pointer) is compared in full. The size argument gets boundary values (0, the 0x1FFFFFFF mask edges, huge values that wrap) as well as random ones.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005cd0c0.cpp"

namespace {
void* __cdecl MMalloc(uint32_t n) { lab::rec(0x005A0D7B, nullptr, n); return lab::retPtr(); }
} // namespace

LAB_TEST(0x005CD0C0, 63, FUN_005cd0c0) {
    typedef uint32_t(__cdecl * Fn)(uint32_t);
    const Fn original = (Fn)0x005CD0C0;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.sites({0x005CD0EB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    alignas(16) uint8_t heap[0x100];
    alignas(16) uint8_t alloc[0x20];
    lab::g_retPtrs = {heap + 0x10, heap + 0x14, heap + 0x18, heap + 0x1C, heap + 0x20, heap + 0x2F, heap + 0x30, heap + 0x41, heap + 0x5C};
    lab::Scene sc;
    sc.add(heap, sizeof heap);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    static const uint32_t edge[] = {0u, 1u, 15u, 16u, 0x1FFFFFEFu, 0x1FFFFFF0u, 0x1FFFFFFFu, 0x20000000u, 0xFFFFFFF0u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0xE0000010u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, heap, sizeof heap);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t size = (c.rng.below(3) == 0) ? edge[c.rng.below(sizeof edge / sizeof edge[0])] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(size); }, [&] { return h2::impl::FUN_005cd0c0(size); });
    }
    lab::g_retPtrs.clear();
}
