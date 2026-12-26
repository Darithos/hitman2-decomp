// Differential test: FUN_004d8e60 (0x004D8E60, __thiscall(flags), RET 4) against the original code: vector deleting destructor of a 4-byte-element class. flags & 2: array form (count at this-4,
// 0x005A1483 __stdcall(this, 4, count, 0x004D8E20), RET 16, mocked at 0x004D8E7D), returns this - 4; otherwise stores vtable 0x00653A44 into [this] and returns this; flags & 1 additionally calls the
// operator delete 0x004029D0 (__cdecl, plain RET, mocked at 0x004D8E88 / 0x004D8EA4). Only the low byte of the argument is read (the high bytes are random junk here).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d8e60.cpp"

namespace {
uint32_t __stdcall k8e60_Iter(uint32_t a, uint32_t b, uint32_t cnt, uint32_t fn) { lab::rec(0x005A1483, nullptr, a, b, cnt, fn); return lab::ret32(); }
uint32_t __cdecl k8e60_Del(uint32_t p) { lab::rec(0x004029D0, nullptr, p); return lab::ret32(); }
}

LAB_TEST(0x004D8E60, 83, FUN_004d8e60) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D8E60;
    lab::CallMocks cm;
    cm.mock(0x005A1483, (void*)&k8e60_Iter);
    cm.mock(0x004029D0, (void*)&k8e60_Del);
    cm.sites({0x004D8E7D, 0x004D8E88, 0x004D8EA4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[64];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* const self = blk + 16;                                // [this-4] is the element count of the array form
        const uint32_t flags = (c.rng.u32() & 0xFFFFFF00u) | (i & 3u) | (c.rng.below(4) ? 0u : (c.rng.u32() & 0xFCu));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_004d8e60(self, nullptr, flags); });
    }
}
