// Differential test: ZSHAPE_vf128 (0x0044F770) against the original code. Lab v2: the three direct callees are mocked (tests/lab/callmock.h):
//   0x0044F750  __thiscall(this), plain RET -> pointer to the point count (a dword in its own block)
//   0x004DFA10  __cdecl(size)               -> pointer to the allocation block (filled with scripted bytes on every call, so the -1.0f markers and the copied dwords
//                                              are the only things that can make the post-state agree); 0 for a zero-sized request about half of the time
//   0x0044F730  __thiscall(this), plain RET -> pointer to the point array (random bytes, 0x24 per point)
// The original is `void` but leaves a value in EAX on every path (this+8, 0, the point-array pointer, or the running source pointer): the full EAX is compared.
// Counts n = 0..10 (n = 1 gives a zero-sized allocation that may fail: the `xor eax,eax` path; a failed non-empty allocation would crash the original itself).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHAPE_vf128.cpp"

namespace {
alignas(16) uint8_t g_cnt[16];
alignas(16) uint8_t g_pts[0x24 * 12 + 0x40];
alignas(16) uint8_t g_buf[0x34 * 12 + 0x20];
bool g_allocFails = false;
uint32_t __fastcall MockCount(void* self, void*) {
    lab::rec(0x0044F750, self);
    return (uint32_t)(uintptr_t)g_cnt;
}
uint32_t __fastcall MockPoints(void* self, void*) {
    lab::rec(0x0044F730, self);
    return (uint32_t)(uintptr_t)g_pts;
}
uint32_t __cdecl MockAlloc(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    for (size_t k = 0; k < sizeof g_buf; ++k) g_buf[k] = (uint8_t)lab::ret32();
    return g_allocFails ? 0u : (uint32_t)(uintptr_t)g_buf;
}
} // namespace

LAB_TEST(0x0044F770, 206, ZSHAPE_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044F770;
    lab::CallMocks cm;
    cm.mock(0x0044F750, (void*)&MockCount);
    cm.mock(0x0044F730, (void*)&MockPoints);
    cm.mock(0x004DFA10, (void*)&MockAlloc);
    cm.sites({0x0044F788, 0x0044F7A3, 0x0044F7D5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(g_cnt, sizeof g_cnt);
    sc.add(g_pts, sizeof g_pts);
    sc.add(g_buf, sizeof g_buf);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, g_cnt, sizeof g_cnt);
        lab::fill(c.rng, g_pts, sizeof g_pts);
        lab::fill(c.rng, g_buf, sizeof g_buf);
        lab::putp(self, 8, obj);
        if (c.rng.below(5) == 0) lab::put32(obj, 0x68, 0u);                        // no point source
        else if (c.rng.coin()) lab::put32(obj, 0x68, 1u + c.rng.below(0x100));
        uint32_t n = c.rng.below(11);
        if (c.rng.below(8) == 0) n = 1;
        if (c.rng.below(10) == 0) n = 0;
        lab::put32(g_cnt, 0, n);
        g_allocFails = (n == 1) && c.rng.coin();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSHAPE_vf128(self, nullptr); });
    }
}
