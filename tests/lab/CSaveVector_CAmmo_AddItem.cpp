// Differential test: CSaveVector_CAmmo_AddItem (0x00555E30, __thiscall, 1 stack arg, RET 4) against the original. Three shapes per iteration: no growth (n < cap), growth with
// an allocation (cap from -2 to 5, the old array holds the n records the copy loop reads), growth with a failed allocation (0x004DFA10 returns 0: n is chosen negative with
// n * 0x88 == the address of a test block, so the original's final copy into data[n] = 0 + n * 0x88 lands in test memory and the copy loop is skipped).
// Mocked: 0x004DFA10 (__cdecl, logs the size, returns the new block or 0), 0x004029D0 (__cdecl, naked pass-through: logs the pointer, returns entry EAX / AL only / full).
// EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/CSaveVector_CAmmo_AddItem.cpp"

namespace {
alignas(16) uint8_t T555E30_old[10 * 0x88];
alignas(16) uint8_t T555E30_new[16 * 0x88];
alignas(16) uint8_t T555E30_tgt[0x100];
bool T555E30_null = false;

uint32_t __cdecl T555E30_MAlloc(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    return T555E30_null ? 0u : (uint32_t)(uintptr_t)T555E30_new;
}
uint32_t __cdecl T555E30_HFree(uint32_t eaxIn, uint32_t p) {
    lab::rec(0x004029D0, nullptr, p, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T555E30_MFree() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        call T555E30_HFree
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00555E30, 352, CSaveVector_CAmmo_AddItem) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00555E30;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&T555E30_MAlloc);
    cm.mock(0x004029D0, (void*)&T555E30_MFree);
    cm.sites({0x00555E9E, 0x00555F7E});
    if (!cm.ok()) c.fail("call mock setup failed");
    // inverse of 17 mod 2^32 (Newton)
    uint32_t inv = 17u;
    for (int k = 0; k < 6; ++k) inv *= 2u - 17u * inv;
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t item[0x88];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(item, sizeof item);
    sc.add(T555E30_old, sizeof T555E30_old);
    sc.add(T555E30_new, sizeof T555E30_new);
    sc.add(T555E30_tgt, sizeof T555E30_tgt);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, item, sizeof item);
        lab::fill(c.rng, T555E30_old, sizeof T555E30_old);
        lab::fill(c.rng, T555E30_new, sizeof T555E30_new);
        lab::fill(c.rng, T555E30_tgt, sizeof T555E30_tgt);
        lab::putp(self, 8, T555E30_old);
        const uint32_t shape = c.rng.below(5);
        int32_t cap, n;
        T555E30_null = false;
        if (shape <= 1) {
            cap = 1 + (int32_t)c.rng.below(9);
            n = (int32_t)c.rng.below((uint32_t)cap);
        } else if (shape <= 3) {
            cap = (int32_t)c.rng.below(8) - 2;
            const int32_t lo = cap < 0 ? 0 : cap;
            n = lo + (int32_t)c.rng.below((uint32_t)(10 - lo));
        } else {
            T555E30_null = true;
            const uint32_t addr = (uint32_t)(uintptr_t)(T555E30_tgt + 8 * c.rng.below(4));
            n = (int32_t)(((addr / 8u) * inv & 0x7FFFFFFFu) | 0x80000000u);
            cap = c.rng.below(2) ? n : (int32_t)0x80000000u;
        }
        lab::put32(self, 0, (uint32_t)cap);
        lab::put32(self, 4, (uint32_t)(n - 1));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, item); }, [&] { return h2::impl::CSaveVector_CAmmo_AddItem(self, nullptr, item); });
    }
}
