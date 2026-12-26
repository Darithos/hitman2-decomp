// Differential test: FUN_005e5c40 (0x005E5C40, __thiscall(s), RET 4) against the original code. One 4 KB arena: this = {begin, end, capEnd} at +0; the C string s at +0x40 (length 0..10 + NUL; empty one time in eight);
// the string data at +0x100 (size 0..0x30, capacity size + len + delta with delta in -2..3: the in-place path, the grow path and the boundary between them; one time in eight the string is empty and unallocated:
// begin = end = 0, capEnd = 1, which can only grow). Mocked callees: 0x005A1EF0 (memmove-like, __cdecl (dst, src, n), call sites 0x005E5CD8 / 0x005E5D29; writes n scripted bytes into the arena at dst, returns dst),
// 0x005C9380 (allocator, RET 4, 0x005E5CB0: returns arena+0x400), 0x005D6810 (REGISTER convention: ECX = first, EDX = last, three stack arguments, RET 12, 0x005E5CCA: a __fastcall mock of the same shape that logs ECX,
// EDX and the stack arguments and returns dest + (last - first) like the real one), 0x005C93B0 (free(ptr, bytes), RET 8, 0x005E5CFA). Full EAX (= this) and the post-state of the arena compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e5c40.cpp"

namespace {
uint8_t* g_arena_5e5c40 = nullptr;
uint32_t __cdecl k5e5c40_M5A1EF0(uint32_t d, uint32_t s, uint32_t n) {
    lab::rec(0x005A1EF0, nullptr, d, s, n);
    const uint32_t lo = (uint32_t)(uintptr_t)g_arena_5e5c40;
    if (d >= lo && d + n <= lo + 0x1000 && n <= 0x40) {
        for (uint32_t k = 0; k < n; ++k) reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(d))[k] = static_cast<uint8_t>(lab::ret32());
    }
    return d;
}
uint32_t __fastcall k5e5c40_M5C9380(void* self, void*, uint32_t newcap) { lab::rec(0x005C9380, self, newcap); return (uint32_t)(uintptr_t)(g_arena_5e5c40 + 0x400); }
uint32_t __fastcall k5e5c40_M5D6810(uint32_t first, uint32_t last, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x005D6810, nullptr, first, last, a, b, c);
    const int32_t n = static_cast<int32_t>(last - first);
    return a + (n > 0 ? static_cast<uint32_t>(n) : 0u);
}
uint32_t __fastcall k5e5c40_M5C93B0(void* self, void*, uint32_t p, uint32_t n) { lab::rec(0x005C93B0, self, p, n); return lab::ret32(); }
} // namespace

LAB_TEST(0x005E5C40, 276, FUN_005e5c40) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005E5C40;
    lab::g_env.log.reserve(1 << 16);                       // no heap growth (a syscall) while the original is being traced
    lab::CallMocks cm;
    cm.mock(0x005A1EF0, (void*)&k5e5c40_M5A1EF0);
    cm.mock(0x005C9380, (void*)&k5e5c40_M5C9380);
    cm.mock(0x005D6810, (void*)&k5e5c40_M5D6810);
    cm.mock(0x005C93B0, (void*)&k5e5c40_M5C93B0);
    cm.sites({0x005E5CB0, 0x005E5CCA, 0x005E5CD8, 0x005E5CFA, 0x005E5D29});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(256) uint8_t arena[0x1000];
    g_arena_5e5c40 = arena;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* const self = arena;
        char* const s = reinterpret_cast<char*>(arena + 0x40);
        const uint32_t len = c.rng.below(8) == 0 ? 0u : 1 + c.rng.below(10);
        for (uint32_t k = 0; k < len; ++k) if (s[k] == 0) s[k] = 'x';
        s[len] = 0;
        if (c.rng.below(8) == 0) {
            lab::put32(self, 0, 0);
            lab::put32(self, 4, 0);
            lab::put32(self, 8, 1);
        } else {
            const uint32_t size = c.rng.below(0x31);
            const int32_t delta = static_cast<int32_t>(c.rng.below(6)) - 2;
            const uint32_t capBytes = size + len + delta;
            lab::putp(self, 0, arena + 0x100);
            lab::putp(self, 4, arena + 0x100 + size);
            lab::putp(self, 8, arena + 0x100 + capBytes);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, s); },
                  [&] { return h2::impl::FUN_005e5c40(self, nullptr, s); });
    }
    g_arena_5e5c40 = nullptr;
}
