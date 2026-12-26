// Differential test: FUN_005b9270 (0x005B9270, __thiscall, four stack arguments src/size/owner/before, RET 0x10) against the original code. The inlined operator_new reads the allocator pointer
// global 0x006A8C58 (through the .rdata cell 0x006643CC): non-null -> slot 1 of the allocator object (one stack argument, RET 4; mocked in a MockVT, returns one of three 0x80-byte heap
// blocks), null -> CRT malloc 0x005A0D7B (cdecl, one argument = size & 0x1FFFFFFF; mocked at its call site 0x005B9293, returns a heap block). The data is copied from a source block into
// the returned block (size 0..40: every residue mod 4: dword and byte tails; the copy is compared through the heap blocks) and the node is linked: before a non-null `before` that has a
// previous node (both link-in branches) or none, or at the tail of an owner whose list is empty / non-empty. EAX = this compared in full; objects and owner/node blocks compared after.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b9270.cpp"

namespace {
uint32_t __cdecl sth_9270_Malloc(uint32_t n) {
    lab::rec(0x005A0D7Bu, nullptr, n);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
} // namespace

LAB_TEST(0x005B9270, 174, FUN_005b9270) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t, void*, void*);
    const Fn original = (Fn)0x005B9270;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&sth_9270_Malloc);
    cm.sites({0x005B9293});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t owner[0x30];
    alignas(16) uint8_t before[0x20];
    alignas(16) uint8_t prevn[0x20];
    alignas(16) uint8_t tailn[0x20];
    alignas(16) uint8_t alloc[0x20];
    alignas(16) uint8_t heap[3][0x80];
    alignas(16) uint8_t src[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(before, sizeof before);
    sc.add(prevn, sizeof prevn);
    sc.add(tailn, sizeof tailn);
    for (int k = 0; k < 3; ++k) sc.add(heap[k], 0x80);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int k = 0; k < 3; ++k) lab::g_retPtrs.push_back(heap[k]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, before, sizeof before);
        lab::fill(c.rng, prevn, sizeof prevn);
        lab::fill(c.rng, tailn, sizeof tailn);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, src, sizeof src);
        for (int k = 0; k < 3; ++k) lab::fill(c.rng, heap[k], 0x80);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0); else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t size = c.rng.below(41);
        const bool useBefore = c.rng.coin();
        lab::putp(before, 4, c.rng.coin() ? static_cast<void*>(prevn) : nullptr);      // before's previous node
        lab::putp(owner, 0x1C, c.rng.coin() ? static_cast<void*>(tailn) : nullptr);    // owner's tail
        void* const bf = useBefore ? static_cast<void*>(before) : nullptr;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src, size, owner, bf); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005b9270(self, nullptr, src, size, owner, bf); });
    }
    lab::g_retPtrs.clear();
}
