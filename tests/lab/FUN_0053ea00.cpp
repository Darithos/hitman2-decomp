// Differential test: FUN_0053ea00 (0x0053EA00, __thiscall(this), plain RET) against the original. Mocks: 0x00455290 (site 0x0053EA06, thiscall, plain RET)
// logs ECX; 0x005C2BE0 (site 0x0053EA0F, thiscall ctor, plain RET) writes what the real one writes (9 dwords: 1.0f at +0x00 / +0x10 / +0x20... exactly its
// stores: 0 at +0x1C/+0x20/+0x0C/+0x14/+0x00/+0x04, 1.0f at +0x18/+0x10/+0x08) and remembers its ECX (a stack address: not logged, compared below).
// this->vf32 (+0x80, RET 8) is a NAKED mock that logs ECX, its entry EAX (the vtable pointer: callee-EAX rule), whether EDX equals its first argument and
// whether that argument is the ctor's ECX, the distance between its two arguments, and a hash of the 0x30 bytes from the second argument (vector +
// transform); it returns its entry EAX or a random value. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0053ea00.cpp"

namespace {
uint32_t g53ea00Ctor = 0;
uint32_t __fastcall t53ea00_M5290(void* self, void*) { lab::rec(0x00455290, self); return lab::ret32(); }
uint32_t __fastcall t53ea00_MCtor(void* self, void*) {
    uint8_t* p = (uint8_t*)self;
    lab::put32(p, 0x1C, 0); lab::put32(p, 0x20, 0); lab::put32(p, 0x18, 0x3F800000u);
    lab::put32(p, 0x0C, 0); lab::put32(p, 0x10, 0x3F800000u); lab::put32(p, 0x14, 0);
    lab::put32(p, 0x00, 0); lab::put32(p, 0x04, 0); lab::put32(p, 0x08, 0x3F800000u);
    g53ea00Ctor = (uint32_t)(uintptr_t)self;
    lab::rec(0x005C2BE0, nullptr);
    return 0u;
}
uint32_t __cdecl t53ea00_V(uint32_t eaxIn, uint32_t ecxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    uint32_t h = 2166136261u;
    for (uint32_t k = 0; k < 0x30; ++k) h = (h ^ ((const uint8_t*)(uintptr_t)a2)[k]) * 16777619u;
    lab::rec(32, (void*)(uintptr_t)ecxIn, eaxIn, (uint32_t)(edxIn == a1), (uint32_t)(a1 == g53ea00Ctor), a1 - a2, h);
    return (lab::ret32() & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void t53ea00_Vf32() { __asm { push dword ptr [esp + 8]
                                                 push dword ptr [esp + 8]
                                                 push edx
                                                 push ecx
                                                 push eax
                                                 call t53ea00_V
                                                 add  esp, 20
                                                 ret  8 } }
} // namespace

LAB_TEST(0x0053EA00, 69, FUN_0053ea00) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x0053EA00;
    lab::CallMocks cm;
    cm.mock(0x00455290, (void*)&t53ea00_M5290);
    cm.mock(0x005C2BE0, (void*)&t53ea00_MCtor);
    cm.sites({0x0053EA06, 0x0053EA0F});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    lab::MockVT vt;
    vt.set(32, (void*)&t53ea00_Vf32);
    alignas(16) static uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t junkEdx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (void*)(uintptr_t)junkEdx); },
                  [&] { return h2::impl::FUN_0053ea00(self, (void*)(uintptr_t)junkEdx); });
    }
}
