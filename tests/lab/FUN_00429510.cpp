// Differential test: FUN_00429510 (0x00429510, __thiscall(), plain RET) against the original code. The allocator 0x004DFA10 (__cdecl, one argument, `push ; call ; add esp,8` after both
// calls) is mocked: it logs the size and returns one of two test blocks (0x3FC0 bytes for the 0x3FC0 request, 0x3FC for the other) that are part of the Scene, so the identity table the
// loop writes (0..0x1FD as words) is compared. The object is packed (fields at +0x51 / +0x55 / +0x59, unaligned). EAX = 0x1FE in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429510.cpp"

namespace {
uint8_t* g_t9510b1 = nullptr;
uint8_t* g_t9510b2 = nullptr;
void* __cdecl T9510New(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return n == 0x3FC0u ? g_t9510b1 : g_t9510b2;
}
} // namespace

LAB_TEST(0x00429510, 67, FUN_00429510) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00429510;
    static uint8_t b1[0x3FC0 + 16];
    static uint8_t b2[0x3FC + 16];
    g_t9510b1 = b1;
    g_t9510b2 = b2;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&T9510New);
    cm.sites({0x0042951F, 0x0042952C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(b1, sizeof b1);
    sc.add(b2, sizeof b2);
    lab::fill(c.rng, b1, sizeof b1);
    for (int i = 0; i < 1000; ++i) {                      // 3 cases per iteration (>= 3000 cases); the 510-iteration table loop is single-stepped
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, b2, sizeof b2);
        lab::fill(c.rng, b1, 0x100);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00429510(self, nullptr); });
    }
}
