// Differential test: ZTTFONT_vf150 (0x004C3D40) against the original code. Double-indirection dword getter: the whole EAX is the loaded value.
#include "lab.h"
#include "../../src/engine/ZTTFONT_vf150.cpp"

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

LAB_TEST(0x004C3D40, 10, ZTTFONT_vf150) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C3D40;
    alignas(16) uint8_t self[0x1000];
    alignas(16) uint8_t inner[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        lab::putp(self, 0x9C, inner);
        int d1 = -1, d2 = -1;
        const uint32_t e = c.rng.u32();
        espCall0((const void*)0x004C3D40, self, e, &d1);
        espCall0((const void*)&h2::impl::ZTTFONT_vf150, self, e, &d2);
        c.eq32((uint32_t)d1, 0u, "ESP delta of the original");
        c.eq32((uint32_t)d2, 0u, "ESP delta of mine");
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTTFONT_vf150(self, nullptr); });
    }
}
