// Differential test: FUN_005df800 (0x005DF800, no argument, plain RET) against the original code: `mov eax,0x00680DF4 ; ret` (the address of a constant, nothing is read). ECX and EDX are
// set to random values by the driver (they must not matter); EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005df800.cpp"

namespace {
__declspec(noinline) uint32_t Drive(void* fn, uint32_t ecxv, uint32_t edxv) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        mov  ecx, ecxv
        mov  edx, edxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x005DF800, 6, FUN_005df800) {
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        const uint32_t ecxv = c.rng.u32(), edxv = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return Drive((void*)0x005DF800, ecxv, edxv); },
                  [&] { return Drive((void*)&h2::impl::FUN_005df800, ecxv, edxv); });
    }
}
