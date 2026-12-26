// Differential test: FUN_005c1750 (0x005C1750, scalar deleting destructor, RET 4) against the original code. The vtable is stored, the pointer at this+4 is freed through the inlined
// operator_delete (allocator global 0x006A8C58 reached through the .rdata cell 0x006643CC: an object whose vtable slot 3 takes one argument, mocked in a MockVT, or null which calls
// 0x005A0D12 (CRT free, __cdecl, one argument, mocked at the call sites 0x005C1770 / 0x005C1796)); with bit 0 of the flags the object itself is freed the same way. EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c1750.cpp"

namespace {
void __cdecl MFree(void* p) { lab::rec(0x005A0D12, nullptr, p); }
} // namespace

LAB_TEST(0x005C1750, 84, FUN_005c1750) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C1750;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005C1770, 0x005C1796});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005c1750(self, nullptr, flags); });
    }
}
