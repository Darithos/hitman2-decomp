// Differential test: FUN_00461830 (0x00461830, __thiscall, no argument, plain RET) against the original code. The count at this+0x6B3 (an unaligned signed dword) is driven through
// negative, zero, one, small and large values; the callee 0x00461DD0 (__thiscall, one stack argument, RET 4, writes EAX first thing) is mocked at 0x00461842: it logs ECX and the argument
// (count - 1) and returns a random full EAX. EAX = the count (<= 0 path) or the mock's result; the stored (decremented) count is part of the post-state, and it must already be stored
// when the mock runs (the mock logs the dword at this+0x6B3).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00461830.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M461DD0(void* self, void*, uint32_t a) {
    lab::rec(0x00461DD0, self, a, lab::get32(g_self, 0x6B3));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00461830, 24, FUN_00461830) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00461830;
    lab::CallMocks cm;
    cm.mock(0x00461DD0, (void*)&M461DD0);
    cm.sites({0x00461842});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x6C0];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kCounts[] = {0u, 1u, 2u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0x40u, 0x3Fu, 5u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) != 0) lab::put32(self, 0x6B3, kCounts[c.rng.below(sizeof kCounts / sizeof kCounts[0])]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00461830(self, nullptr); });
    }
}
