// Differential test: FUN_005554e0 (0x005554E0; thiscall, one stack argument, RET 4) against the original. Direct callees mocked: 0x005529D0 (ECX = stream, RET 0) and 0x00552940 (ECX = stream, two
// stack arguments (pointer, size), RET 8): the mock logs the size and the first 64 bytes behind the pointer (for the 4-byte count writes the pointer is the original's own argument slot: a stack address,
// never logged), logs the pointer itself when size != 4, and returns 0 with a scripted probability (1 .. 11 calls decide where the stream fails) else a random non-zero full EAX. A mock sometimes
// rewrites a count / an array pointer in the object (the original reads each right before its use). The full EAX is compared (failure: exactly 0; success: (last result & ~0xFF) | 1).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005554e0.cpp"

namespace {
alignas(16) uint8_t g_self_5554e0[0x80];
alignas(16) uint8_t g_arrays_5554e0[5][0x400];
int g_failAt_5554e0 = 0, g_call_5554e0 = 0;
bool g_scribble_5554e0 = false;
uint32_t __fastcall MW_5554e0(void* self, void*, const uint8_t* p, uint32_t size) {
    lab::rec(0x00552940, self, size);
    if (size != 4) lab::g_env.log.push_back((uint32_t)(uintptr_t)p);
    for (uint32_t k = 0; k < size && k < 64; ++k) lab::g_env.log.push_back(p[k]);
    if (g_scribble_5554e0) {
        const uint32_t r = lab::ret32();
        if ((r & 3) == 0) {
            static const uint32_t offs[5] = {0x04, 0x10, 0x1C, 0x28, 0x34};                                                  // the counts
            lab::put32(g_self_5554e0, offs[(r >> 4) % 5], (r >> 8) % 6);
        }
    }
    ++g_call_5554e0;
    if (g_call_5554e0 == g_failAt_5554e0) return 0u;
    return lab::ret32() | 1u;
}
} // namespace

LAB_TEST(0x005554E0, 309, FUN_005554e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005554E0;
    alignas(16) uint8_t stream[0x20];
    lab::CallMocks cm;
    cm.mock(0x005529D0, (void*)&lab::MockU32<0x005529D0>::fn);
    cm.mock(0x00552940, (void*)&MW_5554e0);
    cm.sites({0x005554EA, 0x00555500, 0x0055551E, 0x0055553C, 0x0055555A, 0x00555578, 0x00555596, 0x005555B0, 0x005555CA, 0x005555E4, 0x005555FE});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    sc.add(g_self_5554e0, sizeof g_self_5554e0);
    sc.add(stream, sizeof stream);
    for (int a = 0; a < 5; ++a) sc.add(g_arrays_5554e0[a], sizeof g_arrays_5554e0[a]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self_5554e0, sizeof g_self_5554e0);
        lab::fill(c.rng, stream, sizeof stream);
        for (int a = 0; a < 5; ++a) lab::fill(c.rng, g_arrays_5554e0[a], sizeof g_arrays_5554e0[a]);
        static const uint32_t cnt[5] = {0x04, 0x10, 0x1C, 0x28, 0x34}, arr[5] = {0x08, 0x14, 0x20, 0x2C, 0x38};
        for (int a = 0; a < 5; ++a) {
            lab::put32(g_self_5554e0, cnt[a], c.rng.below(6) == 0 ? 0xFFFFFFFFu : c.rng.below(5));
            lab::putp(g_self_5554e0, arr[a], g_arrays_5554e0[a]);
        }
        g_call_5554e0 = 0;
        g_failAt_5554e0 = (i % 12) == 11 ? 0 : 1 + (i % 12);        // 0: never fails
        g_scribble_5554e0 = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { g_call_5554e0 = 0; return original(g_self_5554e0, stream); },
                  [&] { g_call_5554e0 = 0; return h2::impl::FUN_005554e0(g_self_5554e0, nullptr, stream); });
    }
}
