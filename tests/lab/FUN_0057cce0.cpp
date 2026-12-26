// Differential test: FUN_0057cce0 (0x0057CCE0, __thiscall + one unread stack argument, RET 4): table clear 0x0057CEE0 (mocked, no argument, ECX ignored: a __cdecl mock), then the singleton
// pointed to by the global 0x006B5C7C is destroyed through its vtable slot 0 (`push 1 ; call [eax]`) and the global is nulled.
//  * the global is a pointer fixture (a mock object with a MockVT, or null); slot 0 is a NAKED mock that pops its one argument (RET 4), logs ECX / entry EAX / argument and sometimes returns its
//    ENTRY EAX unchanged (the vtable pointer), sometimes only AL replaced, sometimes random: the full EAX proves the preload;
//  * null global: the result is the table-clear mock's result (random, full EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0057cce0.cpp"

namespace {
uint32_t __cdecl C0_Clear() {                                       // 0x0057CEE0: no argument, plain RET, ECX ignored
    lab::rec(0x0057CEE0, nullptr);
    return lab::ret32();
}
uint32_t __cdecl C0_Dtor_H(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0, ecxv, arg, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void C0_Dtor() {                                  // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call C0_Dtor_H
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x0057CCE0, 34, FUN_0057cce0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0057CCE0;
    lab::CallMocks cm;
    cm.mock(0x0057CEE0, (void*)&C0_Clear);
    cm.sites({0x0057CCE0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&C0_Dtor);
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, self, sizeof self);
        lab::putp(obj, 0, vt.slot);
        sc.globalPtr(0x006B5C7C, (c.rng.below(4) != 0) ? (void*)obj : nullptr, sizeof obj);
        const uint32_t a = c.rng.u32();
        void* const ecxv = (i & 1) ? (void*)self : (void*)(uintptr_t)c.rng.u32();     // ECX is never read
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, a); }, [&] { return h2::impl::FUN_0057cce0(ecxv, nullptr, a); });
    }
}
