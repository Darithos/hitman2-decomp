// Differential test: FUN_005b31c0 (0x005B31C0, __fastcall(self, edx_in, a), RET 4) against the original: `return self->vf1(edx_in, a)`. self has a mock vtable whose
// slot 1 is a NAKED pass-through (pops 8, like the real callee by frame evidence): it logs its ECX, its entry EAX (= the vtable pointer), its entry EDX and its two
// stack arguments, and returns its entry EAX unchanged / with only AL replaced / random. EAX compared in full; edx_in and a are random.
#include "lab.h"
#include "../../src/engine/FUN_005b31c0.cpp"

namespace {
uint32_t __cdecl F5b31c0_H(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t p1, uint32_t p2) {
    lab::rec(1u, self, eaxIn, edxIn, p1, p2);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void F5b31c0_M() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call F5b31c0_H
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x005B31C0, 16, FUN_005b31c0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005B31C0;
    lab::MockVT vt;
    vt.set(1, (void*)&F5b31c0_M);
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        void* d = (void*)(uintptr_t)c.rng.u32();
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, d, a); }, [&] { return h2::impl::FUN_005b31c0(self, d, a); });
    }
}
