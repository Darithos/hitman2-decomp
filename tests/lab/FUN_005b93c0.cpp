// Differential test: FUN_005b93c0 (0x005B93C0, __thiscall, no stack argument) against the original code. [this+0x88] = count (0..7, 0 driven), entries of stride 0xC from this+0x18, each
// pointer null or random; the allocator global 0x006A8C58 (reached through the .rdata cell 0x006643CC) is either an object whose vtable slot 3 takes one argument (mocked in a MockVT) or
// null, which calls 0x005A0D12 (CRT free, __cdecl, one argument, mocked at its call site 0x005B93EE). EAX = the re-read count, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b93c0.cpp"

namespace {
void __cdecl MFree(void* p) { lab::rec(0x005A0D12, nullptr, p); }
} // namespace

LAB_TEST(0x005B93C0, 72, FUN_005b93c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B93C0;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005B93EE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3, void*>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        const uint32_t count = (i % 9 == 0) ? 0u : 1u + c.rng.below(7);
        lab::put32(self, 0x88, count);
        for (uint32_t k = 0; k < 7; ++k) if (c.rng.below(3) == 0) lab::put32(self, 0x18 + k * 0xC, 0u);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b93c0(self, nullptr); });
    }
}
