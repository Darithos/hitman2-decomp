// Differential test: FUN_005b7350 (0x005B7350, scalar deleting destructor) against the original code. Callees: 0x005B7390 (__thiscall, no stack argument; mocked at its call site), then for
// flags&1 the inlined operator_delete: the global pointer 0x006A8C58 (reached through the .rdata cell 0x006643CC) is either an allocator object whose vtable slot 3 takes `this` (RET 4: mocked in
// a MockVT), or null, which calls 0x005A0D12 (CRT free, __cdecl, one argument; mocked at its call site). EAX = this, compared in full; flags bit 0 and the null/non-null allocator are both driven.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b7350.cpp"

namespace {
void __cdecl MFree(void* p) { lab::rec(0x005A0D12, nullptr, p); }
} // namespace

LAB_TEST(0x005B7350, 52, FUN_005b7350) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B7350;
    lab::CallMocks cm;
    cm.mock(0x005B7390, (void*)&lab::MockU32<0x005B7390>::fn);          // destructor body: __thiscall, plain RET
    cm.mock(0x005A0D12, (void*)&MFree);                                 // CRT free: __cdecl, one argument
    cm.sites({0x005B7353, 0x005B7376});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3, void*>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005b7350(self, nullptr, flags); });
    }
}
