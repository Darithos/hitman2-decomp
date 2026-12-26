// Differential test: FUN_00564c00 (0x00564C00) against the original code. __thiscall(this, p), RET 4. Every mock is this file's own.
//   [0x006A8C88] the null-handler hook: a naked mock (no argument, plain RET) that logs its entry EAX (= its own address) and returns a random dword;
//               always set (the INT3 paths of a null hook are not driven: cov_waiver, rule (aa))
// Parameter fixture: p = { value dword, in-list* }; the in-list = { holder*, first 0..3, count 0..5 or 0xFFFFFFFF }, holder -> 8 records (value, type
// byte 0 / 2 / other). p's value dword points at a fake record (the element-0 hook path of count 0 uses parameter 1's value = p's value as the record).
// Element 0's value is a float: special patterns (zeros, denormals, infinities, quiet and signalling NaNs) a third of the time.
#include "lab.h"
#include "../../src/engine/FUN_00564c00.cpp"

namespace {
uint32_t __cdecl FUN_00564c00_HHook(uint32_t eaxIn) {
    lab::rec(0x006A8C88, nullptr, eaxIn);
    return lab::ret32();
}
__declspec(naked) void FUN_00564c00_MHook() {
    __asm {
        push eax
        call FUN_00564c00_HHook
        add  esp, 4
        ret
    }
}
} // namespace

LAB_TEST(0x00564C00, 318, FUN_00564c00) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00564C00;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x1D0];
    alignas(16) uint8_t p[0x10];
    alignas(16) uint8_t list[0x10];
    alignas(16) uint8_t holder[0x10];
    alignas(16) uint8_t records[0x40];
    alignas(16) uint8_t fake[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(p, sizeof p);
    sc.add(list, sizeof list);
    sc.add(holder, sizeof holder);
    sc.add(records, sizeof records);
    sc.add(fake, sizeof fake);
    sc.global(0x006A8C88, 4);
    static const uint32_t cnt[] = {0u, 1u, 2u, 3u, 4u, 5u, 0xFFFFFFFFu};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, records, sizeof records);
        lab::fill(c.rng, fake, sizeof fake);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&FUN_00564c00_MHook)));
        lab::putp(self, 0x14, obj);
        lab::putp(p, 0, fake);
        lab::putp(p, 4, list);
        lab::putp(list, 0, holder);
        const uint32_t first = c.rng.below(4);
        lab::put32(list, 4, first);
        lab::put32(list, 8, cnt[c.rng.below(7)]);
        lab::putp(holder, 0, records);
        for (unsigned k = 0; k < 8; ++k) {
            const uint32_t t = c.rng.below(6);
            records[k * 8 + 4] = t <= 2 ? 0u : t <= 4 ? 2u : static_cast<uint8_t>(c.rng.u32() | 1u);
            if (c.rng.below(4) == 0) lab::put32(records, k * 8, 0u);              // e3 value 0 / non-zero
            if (c.rng.below(3) == 0) lab::put32(records, k * 8, lab::specialF32(c.rng));
        }
        {
            const uint32_t t = c.rng.below(6);
            fake[4] = t <= 2 ? 0u : t <= 4 ? 2u : static_cast<uint8_t>(c.rng.u32() | 1u);
            if (c.rng.below(3) == 0) lab::put32(fake, 0, lab::specialF32(c.rng));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); },
                  [&] { return h2::impl::FUN_00564c00(self, nullptr, p); });
    }
}
