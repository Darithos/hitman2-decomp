// Differential test: FUN_0040b180 (0x0040B180, __thiscall, no stack argument, plain RET, entryEax on the null path). The enumerator at this+0x4E has a mock vtable: slot 18 fills the 12-byte
// buffer, slot 21 logs a checksum of the buffer and returns an entry block (whose dword 0 is a pointer or 0) or null, slot 0 (deleting destructor, one stack arg = 1) is a NAKED EAX
// pass-through (returns its entry EAX unchanged / AL replaced / random) so a missing preload thunk fails. 0x004029D0 (__cdecl, 1 arg) is mocked. this+0x4E is null in a quarter of the cases.
// The original is entered through lab::EaxThunk; full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040b180.cpp"

namespace {
uint32_t __fastcall T180_M18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall T180_M21(void* self, void*, void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    lab::rec(21, self, h);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __cdecl T180_M29D0(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
uint32_t __cdecl T180_H0(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(0, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T180_M0() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          call T180_H0
                                          add  esp, 12
                                          ret  4 } }
} // namespace

LAB_TEST(0x0040B180, 97, FUN_0040b180) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040B180);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&T180_M29D0);
    cm.sites({0x0040B1AF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&T180_M0);
    vt.set(18, (void*)&T180_M18);
    vt.set(21, (void*)&T180_M21);
    alignas(16) uint8_t self[0x80], en[0x40], x[3][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    for (int k = 0; k < 3; ++k) sc.add(x[k], sizeof x[k]);
    lab::g_retPtrs = {x[0], x[1], x[2], nullptr, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::putp(en, 0, vt.slot);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, x[k], sizeof x[k]);
            if (c.rng.below(3) == 0) lab::put32(x[k], 0, 0);
        }
        lab::putp(self, 0x4E, c.rng.below(4) == 0 ? nullptr : (void*)en);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040b180(self, k); });
    }
    lab::g_retPtrs.clear();
}
