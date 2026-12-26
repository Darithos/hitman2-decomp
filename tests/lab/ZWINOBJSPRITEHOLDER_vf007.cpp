// Differential test: ZWINOBJSPRITEHOLDER_vf007 (0x005AE000) against the original code. Dword getter: the whole EAX is the loaded value.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf007.cpp"

namespace {
// Calls fn(ECX=self, EDX=edxv) with no stack argument; reports ESP after the call minus ESP before (0 when the callee's RET pops nothing).
__declspec(noinline) uint32_t espCall0(const void* fn, void* self, uint32_t edxv, int* delta) {
    uint32_t r;
    int d;
    __asm {
        mov  ebx, esp
        mov  ecx, self
        mov  edx, edxv
        call fn
        mov  r, eax
        mov  eax, esp
        sub  eax, ebx
        mov  d, eax
    }
    *delta = d;
    return r;
}
} // namespace

LAB_TEST(0x005AE000, 4, ZWINOBJSPRITEHOLDER_vf007) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005AE000;
    alignas(16) uint8_t self[0x1000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        int d1 = -1, d2 = -1;
        const uint32_t e = c.rng.u32();
        espCall0((const void*)0x005AE000, self, e, &d1);
        espCall0((const void*)&h2::impl::ZWINOBJSPRITEHOLDER_vf007, self, e, &d2);
        c.eq32((uint32_t)d1, 0u, "ESP delta of the original");
        c.eq32((uint32_t)d2, 0u, "ESP delta of mine");
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf007(self, nullptr); });
    }
}
