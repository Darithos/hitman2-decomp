// Differential test: ZEngineDataBase_GetMaterialDescTab (0x00422C60) against the original code. The original is called through lab::EaxThunk (random EAX on entry), the full 32-bit EAX is compared
// (EAX = this + 0xAEC (full 32-bit, wraps).), the post-state of the mock object, and the stack pop (RET n) of both the original and ours (esp before/after the call must be equal for a __thiscall call
// with 0 stack argument(s)).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_GetMaterialDescTab.cpp"

namespace {
typedef uint32_t(__thiscall* OFn)(void*);
typedef decltype(&h2::impl::ZEngineDataBase_GetMaterialDescTab) MFn;
MFn volatile g_mine = &h2::impl::ZEngineDataBase_GetMaterialDescTab;          // called through a volatile pointer so the compiler cannot inline it (its RET n must be real)

uint32_t callOrig(OFn f, void* self, bool* spBad) {
    uint32_t s0, s1, r;
    __asm mov s0, esp
    r = f(self);
    __asm mov s1, esp
    if (s0 != s1) *spBad = true;
    return r;
}
uint32_t callMine(void* self, uint32_t k, bool* spBad) {
    const MFn f = g_mine;
    uint32_t s0, s1;
    __asm mov s0, esp
    const uint32_t r = lab::u32Of(f(self, nullptr));
    __asm mov s1, esp
    if (s0 != s1) *spBad = true;
    (void)k;
    return r;
}
} // namespace

LAB_TEST(0x00422C60, 7, ZEngineDataBase_GetMaterialDescTab) {
    lab::EaxThunk th(0x00422C60);
    const OFn original = th.as<OFn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);

    lab::fill(c.rng, self, sizeof self);
    bool spBadO = false, spBadM = false;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();                          // the caller's EAX on entry
        th.set(k);

        void* sv = self;
        switch (c.rng.below(6)) {
            case 0: sv = self; break;
            case 1: sv = reinterpret_cast<void*>(static_cast<uintptr_t>(0u - 0xAECu)); break;      // sum wraps to exactly 0
            case 2: sv = reinterpret_cast<void*>(static_cast<uintptr_t>(0xFFFFFFFFu)); break;
            case 3: sv = reinterpret_cast<void*>(static_cast<uintptr_t>(0u - 0xAECu - 1u)); break;
            case 4: sv = reinterpret_cast<void*>(static_cast<uintptr_t>(0u)); break;
            default: sv = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32())); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return callOrig(original, sv, &spBadO); }, [&] { return callMine(sv, k, &spBadM); });
    }
    if (spBadO) c.fail("the original does not pop exactly 0 stack dword(s) (RET n differs from the signature)");
    if (spBadM) c.fail("our function does not pop exactly 0 stack dword(s)");
}
