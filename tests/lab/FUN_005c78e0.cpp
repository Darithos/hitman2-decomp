// Differential test: FUN_005c78e0 (0x005C78E0, allocate a 0x1C-byte list node and initialise it). RET 4, ECX is not an input (the original is called through a __stdcall type, ECX/EDX are garbage). The global
// allocator pointer 0x006A8C58 (through the .rdata cell 0x006643CC) is either an object whose vtable slot 1 (RET 4, ECX = the allocator) allocates, or null, which calls 0x005A0D7B (CRT malloc front end,
// __cdecl, one argument, mocked at its call site). The mocks return a pointer from a small pool of node blocks or null; EAX = the node (or 0) in full and the node's three dwords are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c78e0.cpp"

namespace {
void* __cdecl MMalloc(uint32_t n) { lab::rec(0x005A0D7B, nullptr, n); return lab::retPtr(); }
} // namespace

LAB_TEST(0x005C78E0, 60, FUN_005c78e0) {
    typedef void*(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x005C78E0;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);                               // CRT malloc front end: __cdecl, one argument
    cm.sites({0x005C78F4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);                   // allocator vf1: one stack argument (the size)
    alignas(16) uint8_t node1[0x20];
    alignas(16) uint8_t node2[0x20];
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(node1, sizeof node1);
    sc.add(node2, sizeof node2);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    lab::g_retPtrs = {nullptr, node1, node2};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, node1, sizeof node1);
        lab::fill(c.rng, node2, sizeof node2);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(v); }, [&] { return h2::impl::FUN_005c78e0(nullptr, nullptr, v); });
    }
    lab::g_retPtrs.clear();
}
