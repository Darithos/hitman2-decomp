// Differential test: FUN_005b9100 (0x005B9100, __thiscall, one stack argument idx, RET 4) against the original code. Twin of FUN_005b9010 (returns node field [0x10]). Pointer table cache of a
// node list: cap [0x10], table [0x14], head [0x18]. idx < cap (cached lookup, table non-null) or idx >= cap (rebuild: free the old table when non-null, vf11 gives the new count 0..7, allocate
// count*4, fill the table from the node chain [8], re-test). The allocator pointer global 0x006A8C58 (through the .rdata cell 0x006643CC) is switched per iteration between a mock allocator object
// (slot 1 allocate: returns one of three heap blocks; slot 3 free: logs) and null (CRT malloc 0x005A0D7B at 0x005B9159 and CRT free 0x005A0D12 at 0x005B912A, cdecl mocks). Returned node field
// compared in full (0 when the node pointer is null or idx >= count). Objects, nodes, old table and heap blocks compared after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b9100.cpp"

namespace {
uint32_t __cdecl sth_9100_Free(uint32_t p) {
    lab::rec(0x005A0D12u, nullptr, p);
    return lab::ret32();
}
uint32_t __cdecl sth_9100_Malloc(uint32_t n) {
    lab::rec(0x005A0D7Bu, nullptr, n);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __fastcall sth_9100_Count(void* self, void*) {
    lab::rec(11, self);
    return lab::ret32() % 8u;
}
} // namespace

LAB_TEST(0x005B9100, 158, FUN_005b9100) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x005B9100;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&sth_9100_Free);
    cm.mock(0x005A0D7B, (void*)&sth_9100_Malloc);
    cm.sites({0x005B912A, 0x005B9159});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT svt, avt;
    svt.set(11, (void*)&sth_9100_Count);
    avt.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    avt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x20];
    alignas(16) uint8_t oldTab[0x40];
    alignas(16) uint8_t heap[3][0x40];
    alignas(16) uint8_t node[6][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(oldTab, sizeof oldTab);
    for (int k = 0; k < 3; ++k) sc.add(heap[k], 0x40);
    for (int k = 0; k < 6; ++k) sc.add(node[k], 0x20);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int k = 0; k < 3; ++k) lab::g_retPtrs.push_back(heap[k]);
    auto nodeOrNull = [&]() -> uint32_t { return c.rng.below(4) == 0 ? 0u : (uint32_t)(uintptr_t)node[c.rng.below(6)]; };
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, oldTab, sizeof oldTab);
        for (int k = 0; k < 3; ++k) { lab::fill(c.rng, heap[k], 0x40); for (uint32_t e = 0; e < 8; ++e) lab::put32(heap[k], e * 4, nodeOrNull()); }
        const uint32_t nn = c.rng.below(7);
        for (int k = 0; k < 6; ++k) {
            lab::fill(c.rng, node[k], 0x20);
            lab::put32(node[k], 8, (uint32_t)k + 1 < nn ? (uint32_t)(uintptr_t)node[k + 1] : 0u);
        }
        lab::putp(self, 0, svt.slot);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0); else sc.globalPtr(0x006A8C58, alloc, 0);
        lab::put32(self, 0x18, nn ? (uint32_t)(uintptr_t)node[0] : 0u);
        for (uint32_t e = 0; e < 8; ++e) lab::put32(oldTab, e * 4, nodeOrNull());
        const uint32_t cap = c.rng.below(8);
        lab::put32(self, 0x10, cap);
        int32_t idx;
        if (cap > 0 && c.rng.coin()) { idx = (int32_t)c.rng.below(cap); lab::putp(self, 0x14, oldTab); }
        else { idx = (int32_t)(cap + c.rng.below(6)); lab::putp(self, 0x14, c.rng.coin() ? static_cast<void*>(oldTab) : nullptr); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::FUN_005b9100(self, nullptr, idx); });
    }
    lab::g_retPtrs.clear();
}
