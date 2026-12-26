// Differential test: ZGEOM_vf017 (0x0043BD70) against the original code. Lab v2: the allocator 0x004DFA10 (__cdecl, one stack arg, the caller pops it) is mocked; it returns
// null or one of two 0x60-byte blocks (the original must only touch the first 0x20 bytes: the Scene compares the rest).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf017.cpp"

namespace {
uint8_t* g_blk[2] = {nullptr, nullptr};
uint32_t __cdecl AllocMock(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t k = lab::ret32() % 5;
    if (k == 0) return 0;                                            // allocation failure
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_blk[k & 1]));
}
}

LAB_TEST(0x0043BD70, 68, ZGEOM_vf017) {
    typedef uint32_t(__thiscall * Fn)(void*);                        // plain RET; EAX = this->0x10 / the new block / 0
    const Fn original = (Fn)0x0043BD70;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&AllocMock);
    cm.sites({0x0043BD7F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], b0[0x60], b1[0x60];
    g_blk[0] = b0; g_blk[1] = b1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(b0, sizeof b0);
    sc.add(b1, sizeof b1);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, b0, sizeof b0);
        lab::fill(c.rng, b1, sizeof b1);
        switch (i & 3) {
            case 0: case 1: lab::put32(self, 0x10, 0); break;        // not allocated yet: the allocator runs
            case 2: lab::put32(self, 0x10, 1); break;                // already set (smallest non-zero)
            default: if (lab::get32(self, 0x10) == 0) lab::put32(self, 0x10, 0x80000000u); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf017(self, nullptr); });
    }
}
