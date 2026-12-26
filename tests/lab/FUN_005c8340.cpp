// Differential test: FUN_005c8340 (0x005C8340, __fastcall(ecx_in, edx_in), plain RET) against the original: `obj = [edx_in+0x44] ; obj->vf1(ecx_in) ; mov al,1`.
// obj has a mock vtable whose slot 1 is a NAKED pass-through (pops 4, like the real callee by frame evidence): it logs its ECX, its entry EAX (= obj), its entry
// EDX (= the vtable pointer) and its stack argument (= ecx_in), and returns its entry EAX unchanged / with only AL replaced / random, so bits 8..31 of the result
// show whether the callee was entered with the original's EAX. EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005c8340.cpp"

namespace {
uint32_t __cdecl F5c8340_H(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t arg) {
    lab::rec(1u, self, eaxIn, edxIn, arg);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void F5c8340_M() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call F5c8340_H
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005C8340, 14, FUN_005c8340) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005C8340;
    lab::MockVT vt;
    vt.set(1, (void*)&F5c8340_M);
    alignas(16) uint8_t rec[0x50], obj[0x20];
    lab::Scene sc;
    sc.add(rec, sizeof rec);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(rec, 0x44, obj);
        lab::putp(obj, 0, vt.slot);
        void* e = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e, rec); }, [&] { return h2::impl::FUN_005c8340(e, rec); });
    }
}
