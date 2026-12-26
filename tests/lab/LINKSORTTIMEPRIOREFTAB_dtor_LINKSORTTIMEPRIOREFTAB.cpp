// Differential test: LINKSORTTIMEPRIOREFTAB_dtor_LINKSORTTIMEPRIOREFTAB (0x005AF990, scalar deleting destructor). Callees: 0x005AF9D0 (destructor body: __thiscall, no stack argument, plain RET;
// mocked at its call site), then for flags&1 the inlined operator_delete: the global pointer 0x006A8C58 (reached through the .rdata cell 0x006643CC) is either an allocator object whose
// vtable slot 3 takes `this` (RET 4: mocked in a MockVT), or null, which calls 0x005A0D12 (CRT free, __cdecl, one argument; mocked at its call site). EAX = this, compared in full; flags
// bit 0 (and the other flag bits, which must be ignored) and the null/non-null allocator are all driven.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/LINKSORTTIMEPRIOREFTAB_dtor_LINKSORTTIMEPRIOREFTAB.cpp"

namespace {
void __cdecl MFree(void* p) { lab::rec(0x005A0D12, nullptr, p); }
} // namespace

LAB_TEST(0x005AF990, 52, LINKSORTTIMEPRIOREFTAB_dtor_LINKSORTTIMEPRIOREFTAB) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AF990;
    lab::CallMocks cm;
    cm.mock(0x005AF9D0, (void*)&lab::MockU32<0x005AF9D0>::fn);          // destructor body: __thiscall, plain RET
    cm.mock(0x005A0D12, (void*)&MFree);                                 // CRT free: __cdecl, one argument
    cm.sites({0x005AF993, 0x005AF9B6});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::LINKSORTTIMEPRIOREFTAB_dtor_LINKSORTTIMEPRIOREFTAB(self, nullptr, flags); });
    }
}
