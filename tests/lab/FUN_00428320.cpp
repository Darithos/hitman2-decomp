// Differential test: FUN_00428320 (0x00428320, __thiscall(a), RET 4) against the original code. The lookup 0x004282C0 (__thiscall, RET 4, it hands ECX on to 0x00428260) is mocked (0 a quarter
// of the time, else a non-zero value); the pool object [this+8] has a mock vtable whose slot 4 (= [vtable+0x10], ONE stack argument) is a NAKED pass-through: it returns the entry EAX
// (the vtable pointer), or only AL replaced, or a random EAX (AL = 0 a third of the time), and logs the entry EAX, so a missing preload in the reimplementation shows up. The mask at
// pool+0x10 is <= 0x3F so the cleared table slot lies inside the table block. Full EAX compared (partial-AL results: bits 8..31 from the argument pointer / the call result / the table pointer).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428320.cpp"

namespace {
uint32_t __cdecl T8320H(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(4, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | ((x % 3 == 0) ? 0u : (x & 0xFFu)); }
        default: { const uint32_t x = lab::ret32(); return (x % 3 == 0) ? (x & 0xFFFFFF00u) : x; }
    }
}
__declspec(naked) void T8320M4() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           call T8320H
                                           add  esp, 12
                                           ret  4 } }
uint32_t __fastcall T8320Find(void* ecx, void*, uint32_t a) {
    lab::rec(0x004282C0, ecx, a);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : r;
}
} // namespace

LAB_TEST(0x00428320, 76, FUN_00428320) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00428320;
    lab::CallMocks cm;
    cm.mock(0x004282C0, (void*)&T8320Find);
    cm.sites({0x00428334});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&T8320M4);                               // [vtable+0x10] of the pool object at this+8 (vtable address unknown: receiver loaded from this+8)
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t pool[0x40];
    alignas(16) uint8_t table[0x108];
    alignas(16) uint8_t a[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    sc.add(table, sizeof table);
    sc.add(a, sizeof a);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::fill(c.rng, table, sizeof table);
        lab::fill(c.rng, a, sizeof a);
        lab::putp(self, 8, pool);
        lab::putp(self, 0xC, table + c.rng.below(4));
        lab::putp(pool, 0, vt.slot);
        lab::put32(pool, 0x10, c.rng.u32() & 0x3Fu);
        uint32_t f = h2::rd<uint32_t>(a, 0x3C);
        f = (c.rng.below(3) == 0) ? (f | 0x08000000u) : (f & ~0x08000000u);
        lab::put32(a, 0x3C, f);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00428320(self, nullptr, a); });
    }
}
