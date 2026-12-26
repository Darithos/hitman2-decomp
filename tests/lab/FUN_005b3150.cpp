// Differential test: FUN_005b3150 (0x005B3150, __thiscall(flags), RET 4) against the original code. The vtable word, the buffer call 0x005FCB30 (mocked at 0x005B3160: __thiscall, no stack
// argument, plain RET), the allocator pointer global 0x006A8C58 (the pointee of the .rdata cell 0x006643CC; declared here as a pointer global, also driven as null) with a mock object whose
// vtable slot 3 (0xC) takes one argument (`this`), and the CRT free 0x005A0D12 (cdecl, one argument; mocked at 0x005B3183) used when no allocator exists. flags bit 0 selects the free path.
// EAX = this on every path (compared in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b3150.cpp"

namespace {
void __cdecl MFree(void* p) { lab::rec(0x005A0D12, nullptr, p); }
}

LAB_TEST(0x005B3150, 65, FUN_005b3150) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B3150;
    lab::CallMocks cm;
    cm.mock(0x005FCB30, (void*)&lab::MockVoid<0x005FCB30>::fn);
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005B3160, 0x005B3183});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t buf[0x20];
    alignas(16) uint8_t alloc[0x20];
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockVoid<3, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        lab::put32(self, 4, c.rng.below(4) == 0 ? 0u : (uint32_t)(uintptr_t)buf);
        if (c.rng.below(4) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005b3150(self, nullptr, flags); });
    }
}
