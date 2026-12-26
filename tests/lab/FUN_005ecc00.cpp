// Differential test: FUN_005ecc00 (0x005ECC00): this+0xA273 = (low byte of a1 != 0) && [r+0xC8] != 0, r = this.vf41(); EAX = (r & 0xFFFFFF00) | byte [this+0xA273] (only AL is written).
// Slot 41 of `this` is a NAKED pass-through mock (no stack argument, plain RET) that logs ECX and the entry EAX and returns the ENTRY EAX (= the vtable pointer, a readable block) or a
// test object pointer; when the argument byte is 0 the original never dereferences r, so the mock then may also return arbitrary junk (random full EAX, upper bits kept in the result).
// Driven: low byte of a1 zero / non-zero (the upper bytes of the argument are random: only the low byte counts), [r+0xC8] zero / non-zero.
#include "lab.h"
#include "../../src/engine/FUN_005ecc00.cpp"

namespace {
uint8_t* g_objA = nullptr;
uint8_t* g_objB = nullptr;
bool g_deref = false;
uint32_t __cdecl H41(void* ecxv, uint32_t eaxIn) {
    lab::rec(41, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % (g_deref ? 3u : 4u)) {
        case 0: return eaxIn;
        case 1: return (uint32_t)(uintptr_t)g_objA;
        case 2: return (uint32_t)(uintptr_t)g_objB;
        default: return lab::ret32();             // only when the pointer is not dereferenced
    }
}
__declspec(naked) void M41() {                  // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call H41
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005ECC00, 53, FUN_005ecc00) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005ECC00;
    lab::MockVT vt;
    vt.set(41, (void*)&M41);
    static uint8_t self[0xA280];
    alignas(16) uint8_t objA[0x100];
    alignas(16) uint8_t objB[0x100];
    g_objA = objA;
    g_objB = objB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, 0x80);
        lab::fill(c.rng, self + 0xA260, 0x20);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) objA[0xC8] = 0;
        if (c.rng.below(3) == 0) objB[0xC8] = 0;
        uint32_t a = c.rng.u32();
        if (c.rng.below(3) == 0) a &= 0xFFFFFF00u;                         // low byte zero, upper bytes random
        else if (c.rng.below(5) == 0) a = 1;
        else if ((a & 0xFF) == 0) a |= 0x80;
        g_deref = (a & 0xFF) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ecc00(self, nullptr, a); });
    }
}
