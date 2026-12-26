// Differential test: FUN_005ece00 (0x005ECE00): loop over the pointer array [this+0x803D] (count [this+0x805D], signed), calling 0x005F9CC0(this, [e+0x49]) for every non-null entry whose
// dword at +0x49 is non-null; EAX = the count as last read.
//  * 0x005F9CC0 (__thiscall, ONE stack argument, RET 4) is mocked at its call site 0x005ECE27: it logs ECX and the argument and, driven by the scripted random numbers, CHANGES the count
//    and SWAPS the array pointer between two test arrays (the original re-reads both after every call, so a reimplementation that caches them diverges);
//  * counts -2..6 (zero and negative: the early exit), entries null / non-null, [e+0x49] zero / non-zero.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ece00.cpp"

namespace {
uint8_t* g_arrA = nullptr;
uint8_t* g_arrB = nullptr;
uint32_t __fastcall MCall(void* self, void*, uint32_t a) {
    lab::rec(0x005F9CC0, self, a);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(self, 0x805D, (uint32_t)(int32_t)(lab::ret32() % 8) - 1u);          // count -1..6
    if (((r >> 2) & 3) == 0) lab::putp(self, 0x803D, (((r >> 4) & 1) ? g_arrA : g_arrB));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005ECE00, 58, FUN_005ece00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ECE00;
    lab::CallMocks cm;
    cm.mock(0x005F9CC0, (void*)&MCall);
    cm.sites({0x005ECE27});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x8100];
    alignas(16) uint8_t arrA[8 * 4];
    alignas(16) uint8_t arrB[8 * 4];
    alignas(16) uint8_t el[6][0x60];
    g_arrA = arrA;
    g_arrB = arrB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arrA, sizeof arrA);
    sc.add(arrB, sizeof arrB);
    for (auto& e : el) sc.add(e, sizeof e);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, 0x40);
        lab::fill(c.rng, self + 0x8000, 0x100);
        for (auto& e : el) {
            lab::fill(c.rng, e, sizeof e);
            if (c.rng.below(4) == 0) lab::put32(e, 0x49, 0);
        }
        for (int k = 0; k < 8; ++k) {
            uint8_t* pa = (c.rng.below(4) == 0) ? nullptr : el[c.rng.below(6)];
            uint8_t* pb = (c.rng.below(4) == 0) ? nullptr : el[c.rng.below(6)];
            lab::putp(arrA, k * 4, pa);
            lab::putp(arrB, k * 4, pb);
        }
        lab::putp(self, 0x803D, (c.rng.below(2) ? arrA : arrB));
        lab::put32(self, 0x805D, (uint32_t)(int32_t)c.rng.below(9) - 2u);                              // -2..6
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ece00(self, nullptr); });
    }
}
