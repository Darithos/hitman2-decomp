// Differential test: FUN_005b2910 (0x005B2910, __thiscall, one stack argument = C string, RET 4). Small-string object: strlen+1 <= 0x7C -> inline buffer this+4; longer -> allocator object at
// [0x006A8C58] (global pointer, slot 1 = call [vt+4], one stack argument = strlen+1, mocked; or null -> the cdecl 0x005A0D7B, mocked at 0x005B2950) -> copy the string with its NUL and store
// the pointer in this+0. EAX = buffer pointer with AL cleared (full EAX compared). Lengths around the 0x7B / 0x7C boundary, empty strings and long strings; the allocator mocks return one of two
// pool blocks at a random small offset. The slot-1 call goes through a naked preload thunk in ours; a pointer result is dereferenced, so the mocks cannot pass EAX through (reported).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b2910.cpp"

namespace {
alignas(16) uint8_t sti_2910_pool[2][0x400];
uint32_t sti_2910_pick() { return (uint32_t)(uintptr_t)(sti_2910_pool[lab::ret32() & 1] + (lab::ret32() & 0x3F)); }
uint32_t __fastcall sti_2910_M1(void* self, void*, uint32_t n) { lab::rec(1, self, n); return sti_2910_pick(); }
uint32_t __cdecl sti_2910_M0D7B(uint32_t a) { lab::rec(0x005A0D7B, nullptr, a); return sti_2910_pick(); }
} // namespace

LAB_TEST(0x005B2910, 99, FUN_005b2910) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005B2910;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&sti_2910_M0D7B);
    cm.sites({0x005B2950});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t str[0x300];
    alignas(16) uint8_t allocObj[0x20];
    lab::MockVT vt;
    vt.set(1, (void*)&sti_2910_M1);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(str, sizeof str);
    for (auto& p : sti_2910_pool) sc.add(p, sizeof p);
    sc.globalPtr(0x006A8C58, allocObj, sizeof allocObj);
    static const uint32_t lens[] = {0, 1, 2, 50, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x80, 120, 200, 0x100, 0x1F0};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, allocObj, sizeof allocObj);
        lab::putp(allocObj, 0, vt.slot);
        for (auto& p : sti_2910_pool) lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, str, sizeof str);
        const uint32_t n = lens[c.rng.below(sizeof lens / sizeof lens[0])];
        for (uint32_t k = 0; k < n; ++k) { if (str[k] == 0) str[k] = 0x41; }
        str[n] = 0;
        sc.globalPtr(0x006A8C58, c.rng.below(4) == 0 ? nullptr : (void*)allocObj, 0);   // sometimes the null allocator -> the cdecl 0x005A0D7B
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, reinterpret_cast<const char*>(str)); },
                  [&] { return h2::impl::FUN_005b2910(self, nullptr, reinterpret_cast<const char*>(str)); });
    }
}
