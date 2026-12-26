// Differential test: FUN_005888a0 (0x005888A0) against the original code: writes the vtable pointer 0x0065DB08 into [this], then tail-jumps to the base destructor body 0x00567410, mocked at the jmp
// site (0x005888A6). The real target never writes EAX (the caller's EAX comes back): the naked pass-through mock returns its entry EAX unchanged / partial / random (and logs it, so the EAX at the
// jump is checked directly). The original runs through lab::EaxThunk with a random entry EAX, passed as `entryEax` to the reimplementation; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005888a0.cpp"

namespace {
uint32_t __cdecl F88A0_H(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00567410, ecxv, eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void F88A0_M() {          // __thiscall, no stack arguments, plain RET
    __asm {
        push eax
        push ecx
        call F88A0_H
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005888A0, 11, FUN_005888a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005888A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00567410, (void*)&F88A0_M);
    cm.sites({0x005888A6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005888a0(self, k); });
    }
}
