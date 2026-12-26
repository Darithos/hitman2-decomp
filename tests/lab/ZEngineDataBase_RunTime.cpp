// Differential test: ZEngineDataBase_RunTime (0x0041FD20) against the original code. The original is called through lab::EaxThunk (random EAX on entry), the full 32-bit EAX is compared
// (EAX = (entry EAX & 0xFFFFFF00) | byte[this+0xBAC].), the post-state of the mock object, and the stack pop (RET n) of both the original and ours (esp before/after the call must be equal for a __thiscall call
// with 0 stack argument(s)).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_RunTime.cpp"

namespace {
typedef uint32_t(__thiscall* OFn)(void*);
typedef decltype(&h2::impl::ZEngineDataBase_RunTime) MFn;
MFn volatile g_mine = &h2::impl::ZEngineDataBase_RunTime;          // called through a volatile pointer so the compiler cannot inline it (its RET n must be real)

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
    const uint32_t r = lab::u32Of(f(self, k));
    __asm mov s1, esp
    if (s0 != s1) *spBad = true;
    (void)k;
    return r;
}
} // namespace

LAB_TEST(0x0041FD20, 7, ZEngineDataBase_RunTime) {
    lab::EaxThunk th(0x0041FD20);
    const OFn original = th.as<OFn>();
    alignas(16) uint8_t self[0xBC0];
    lab::Scene sc;
    sc.add(self, sizeof self);

    lab::fill(c.rng, self, sizeof self);
    bool spBadO = false, spBadM = false;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self + 0xBA0, 0x20);
        const uint32_t k = c.rng.u32();                          // the caller's EAX on entry
        th.set(k);
        { static const uint8_t sp[5] = {0u, 1u, 0x7Fu, 0x80u, 0xFFu}; if (c.rng.below(2)) self[0xBAC] = sp[c.rng.below(5)]; }
        lab::Both(c, sc, c.rng.u32(), [&] { return callOrig(original, self, &spBadO); }, [&] { return callMine(self, k, &spBadM); });
    }
    if (spBadO) c.fail("the original does not pop exactly 0 stack dword(s) (RET n differs from the signature)");
    if (spBadM) c.fail("our function does not pop exactly 0 stack dword(s)");
}
