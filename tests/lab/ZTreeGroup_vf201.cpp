// Differential test: ZTreeGroup_vf201 (0x00457430) against the original code. Indexed dword getter, RET 4. The index is a full 32-bit register: small, negative
// and wrapping values (index*4 overflows) are driven inside an arena that holds the target either way.
#include "lab.h"
#include "../../src/engine/ZTreeGroup_vf201.cpp"

namespace {
// Calls fn(ECX=self, EDX=edxv, one stack dword arg); reports ESP after the call minus ESP before (0 when the callee's RET 4 pops the argument).
__declspec(noinline) uint32_t espCall1(const void* fn, void* self, uint32_t edxv, uint32_t arg, int* delta) {
    uint32_t r;
    int d;
    __asm {
        mov  ebx, esp
        mov  ecx, self
        mov  edx, edxv
        push arg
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

LAB_TEST(0x00457430, 11, ZTreeGroup_vf201) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00457430;
    alignas(16) uint8_t arena[0x2000];
    uint8_t* const self = arena + 0x1000;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint32_t idx;
        switch (c.rng.below(4)) {
        case 0:  idx = c.rng.below(0x300); break;
        case 1:  idx = 0u - (1u + c.rng.below(0x100)); break;
        case 2:  idx = 0x40000000u + c.rng.below(0x300); break;
        default: idx = 0xC0000000u - (1u + c.rng.below(0x100)); break;
        }
        int d1 = -1, d2 = -1;
        const uint32_t e = c.rng.u32();
        espCall1((const void*)0x00457430, self, e, idx, &d1);
        espCall1((const void*)&h2::impl::ZTreeGroup_vf201, self, e, idx, &d2);
        c.eq32((uint32_t)d1, 0u, "ESP delta of the original");
        c.eq32((uint32_t)d2, 0u, "ESP delta of mine");
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::ZTreeGroup_vf201(self, nullptr, idx); });
    }
}
