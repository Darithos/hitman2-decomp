// Differential test: FUN_005789a0 (0x005789A0, __thiscall(val*), RET 4): vector<dword> push_back. Mocks: 0x005C9380 (allocator, __stdcall 1 argument, RET 4: returns the scripted new buffer),
// 0x0050D130 (copy-construct, register convention ECX = dst, EDX = src, plain RET: logs both), 0x005C93B0 (deallocate, __stdcall 2 arguments, RET 8). Both allocator-family callees overwrite ECX
// before reading it, so their mocks do not log ECX. Paths: room left (end != cap, end 0 or a pointer), reallocation with n = 0 (-> 1) or 1..8 elements (-> 2n), the new buffer placed so that
// d = nb + 4n is 0 (the `if (d)` skip) or aliases this->end (the store *d = *val then changes this->end, which drives the second copy loop for 1..3 elements), old capacity 0 or not
// (the deallocate call). this, the old buffer, the arena of the new buffer and the value are Scene regions.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005789a0.cpp"

namespace {
uint32_t f89a0_nb = 0;
uint32_t __stdcall f89a0_Alloc(uint32_t bytes) { lab::rec(0x005C9380, nullptr, bytes); return f89a0_nb; }
void __stdcall f89a0_Free(uint32_t p, uint32_t bytes) { lab::rec(0x005C93B0, nullptr, p, bytes); }
void __fastcall f89a0_Copy(uint32_t dst, uint32_t src) { lab::rec(0x0050D130, nullptr, dst, src); }
}

LAB_TEST(0x005789A0, 272, FUN_005789a0) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint32_t*);
    const Fn original = (Fn)0x005789A0;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&f89a0_Alloc);
    cm.mock(0x005C93B0, (void*)&f89a0_Free);
    cm.mock(0x0050D130, (void*)&f89a0_Copy);
    cm.sites({0x00578A04, 0x00578A1B, 0x00578A56, 0x00578A8C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t arena[0x200], old[0x40], valb[0x10];
    uint8_t* const self = arena + 0x100;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(old, sizeof old);
    sc.add(valb, sizeof valb);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, old, sizeof old);
        lab::fill(c.rng, valb, sizeof valb);
        const uint32_t oldp = (uint32_t)(uintptr_t)old;
        const uint32_t mode = c.rng.below(8);
        if (mode == 0) {                                                  // room left
            const uint32_t e = (c.rng.below(4) == 0) ? 0u : oldp + 4 * c.rng.below(8);
            lab::put32(self, 0, oldp);
            lab::put32(self, 4, e);
            lab::put32(self, 8, c.rng.below(2) ? e + 4 * (1 + c.rng.below(4)) : c.rng.u32());
            f89a0_nb = 0;
        } else {
            const uint32_t n = c.rng.below(9);                               // 0..8 elements, end == cap
            const uint32_t nn = n ? 2 * n : 1;
            const uint32_t e = oldp + 4 * n;
            lab::put32(self, 0, oldp);
            lab::put32(self, 4, e);
            lab::put32(self, 8, e);
            if (c.rng.below(5) == 0) lab::put32(self, 8, e);                 // same (keeps end == cap)
            const uint32_t sel = c.rng.below(6);
            if (sel == 0) {
                f89a0_nb = 0u - 4u * n;                                     // d = nb + 4n = 0: the store is skipped
            } else if (sel <= 2) {
                f89a0_nb = (uint32_t)(uintptr_t)(self + 4) - 4u * n;        // d aliases this->end: *d = *val moves the end
                lab::put32(valb, 0, e + 4u * (1 + c.rng.below(3)));
            } else {
                f89a0_nb = (uint32_t)(uintptr_t)arena;
            }
            (void)nn;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (const uint32_t*)valb); },
                  [&] { return h2::impl::FUN_005789a0(self, nullptr, (const uint32_t*)valb); });
    }
}
