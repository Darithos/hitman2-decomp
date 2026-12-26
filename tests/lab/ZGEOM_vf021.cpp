// Differential test: ZGEOM_vf021 (0x0043BAD0) against the original code. The original is called through lab::EaxThunk (random EAX on entry), the full 32-bit EAX is compared
// (EAX = the argument pointer (all 32 bits).), the post-state of the mock object, and the stack pop (RET n) of both the original and ours (esp before/after the call must be equal for a __thiscall call
// with 1 stack argument(s)).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZGEOM_vf021.cpp"

namespace {
typedef uint32_t(__thiscall* OFn)(void*, uint32_t);
typedef decltype(&h2::impl::ZGEOM_vf021) MFn;
MFn volatile g_mine = &h2::impl::ZGEOM_vf021;          // called through a volatile pointer so the compiler cannot inline it (its RET n must be real)

uint32_t callOrig(OFn f, void* self, uint32_t a0, bool* spBad) {
    uint32_t s0, s1, r;
    __asm mov s0, esp
    r = f(self, a0);
    __asm mov s1, esp
    if (s0 != s1) *spBad = true;
    return r;
}
uint32_t callMine(void* self, uint32_t k, uint32_t a0, bool* spBad) {
    const MFn f = g_mine;
    uint32_t s0, s1;
    __asm mov s0, esp
    const uint32_t r = lab::u32Of(f(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(a0))));
    __asm mov s1, esp
    if (s0 != s1) *spBad = true;
    (void)k;
    return r;
}
} // namespace

LAB_TEST(0x0043BAD0, 13, ZGEOM_vf021) {
    lab::EaxThunk th(0x0043BAD0);
    const OFn original = th.as<OFn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    alignas(16) uint8_t outBuf[0x40];
    uint32_t* const out = reinterpret_cast<uint32_t*>(outBuf);
    sc.add(outBuf, sizeof outBuf);

    lab::fill(c.rng, self, sizeof self);
    bool spBadO = false, spBadM = false;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outBuf, sizeof outBuf);
        const uint32_t k = c.rng.u32();                          // the caller's EAX on entry
        th.set(k);
        uint32_t a0 = c.rng.u32();
        { const uint32_t m = c.rng.below(4);
          if (m == 0) a0 = (uint32_t)(uintptr_t)(outBuf + c.rng.below(0x3D));
          else if (m == 1) a0 = (uint32_t)(uintptr_t)(self + c.rng.below(0x1D));
          else a0 = (uint32_t)(uintptr_t)outBuf; }
        lab::Both(c, sc, c.rng.u32(), [&] { return callOrig(original, self, a0, &spBadO); }, [&] { return callMine(self, k, a0, &spBadM); });
    }
    if (spBadO) c.fail("the original does not pop exactly 1 stack dword(s) (RET n differs from the signature)");
    if (spBadM) c.fail("our function does not pop exactly 1 stack dword(s)");
}
