// Differential test: FUN_00410cf0 (0x00410CF0, __thiscall(s), RET 4): free the old string copy at this+8 (0x004029D0, __cdecl, 1 arg, only when non-null), allocate strlen+1 (0x004DFA10, __cdecl, 1 arg)
// and copy the string. The allocator mock returns a pointer into a 0x80-byte block whose low byte is never 0 (so the AL=0 replacement in EAX is visible); the source string is a random-length
// string with a random content (NUL-free bytes, then a NUL) in its own block, lengths 0..0x30. Full EAX and the post-state of all blocks are compared. The free mock logs its argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00410cf0.cpp"

namespace {
void __cdecl M_free(uint32_t p) { lab::rec(0x004029D0, nullptr, p); }
uint32_t __cdecl M_alloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
} // namespace

LAB_TEST(0x00410CF0, 68, FUN_00410cf0) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x00410CF0;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&M_free);
    cm.mock(0x004DFA10, (void*)&M_alloc);
    cm.sites({0x00410CFD, 0x00410D15});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], str[0x40], dst[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(str, sizeof str);
    sc.add(dst, sizeof dst);
    lab::g_retPtrs = {dst + 4, dst + 0x23};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, str, sizeof str);
        lab::fill(c.rng, dst, sizeof dst);
        for (int k = 0; k < 0x30; ++k) if (str[k] == 0) str[k] = 'a' + (k & 7);      // no NUL inside the first 0x30 bytes
        const uint32_t len = c.rng.below(4) == 0 ? 0u : c.rng.below(0x30);
        str[len] = 0;
        if (c.rng.below(3) == 0) lab::put32(self, 8, 0);                                // no old copy: the free is skipped
        const char* s = reinterpret_cast<const char*>(str);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, s); }, [&] { return h2::impl::FUN_00410cf0(self, nullptr, s); });
    }
    lab::g_retPtrs.clear();
}
