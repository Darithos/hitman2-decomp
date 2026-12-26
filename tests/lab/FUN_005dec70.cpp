// Differential test: FUN_005dec70 (0x005DEC70, __thiscall(a1), RET 4) against the original code: find-or-append in a growable dword array owned by [this+4] (data +0, capacity +4, count +8). Cases: a1 found
// (index returned), count < capacity (append in place), count == capacity (grow: 0x005D4FD0 cdecl alloc of 8*cap bytes mocked to return a pool block, element copy loop, 0x005F4400 cdecl free of the old block
// mocked), empty array (count 0, capacity 0..8). The mocks of the two cdecl callees are at the original's call sites (0x005DECA6, 0x005DECD1). EAX = found index / count-1 after the append (full EAX).
// Alignment filler `lea esp,[esp]` at 0x005DECB9 (7 bytes) is executed on the copy-loop path.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dec70.cpp"

namespace {
uint8_t* t_pool = nullptr;
uint32_t __cdecl t_new(uint32_t n) { lab::rec(0x005D4FD0, nullptr, n); return (uint32_t)(uintptr_t)t_pool; }
uint32_t __cdecl t_free(uint32_t p) { lab::rec(0x005F4400, nullptr, p); return lab::ret32(); }
}

LAB_TEST(0x005DEC70, 135, FUN_005dec70) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005DEC70;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&t_new);
    cm.mock(0x005F4400, (void*)&t_free);
    cm.sites({0x005DECA6, 0x005DECD1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t obj[0x10];
    alignas(16) uint8_t dat[0x40];
    alignas(16) uint8_t pool[0x100];
    t_pool = pool;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(dat, sizeof dat);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, dat, sizeof dat);
        lab::fill(c.rng, pool, sizeof pool);
        lab::putp(self, 4, obj);
        lab::putp(obj, 0, dat);
        const uint32_t cap = (i % 9 == 0) ? 0u : c.rng.below(9);
        const uint32_t cnt = (i % 5 == 0) ? cap : c.rng.below(cap + 1);
        lab::put32(obj, 4, cap);
        lab::put32(obj, 8, cnt);
        uint32_t a1 = c.rng.u32();
        if (cnt > 0 && c.rng.below(3) == 0) std::memcpy(&a1, dat + 4 * c.rng.below(cnt), 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, a1); },
                  [&] { return h2::impl::FUN_005dec70(self, nullptr, a1); });
    }
}
