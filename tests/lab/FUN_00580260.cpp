// Differential test: FUN_00580260 (0x00580260, RET 4, the argument is never read) against the original code: destroy the singleton at the global 0x006B5E64 (a POINTER global).
//  * the direct call 0x00580460 (__thiscall-shaped, ignores ECX, plain RET; mocked at 0x00580266 with MockU32, which logs ECX = the global's value) is made with ECX = the global; its result
//    is the function's EAX when the global is null (the only path without the virtual call);
//  * the global is re-read after the call: a non-null object gets `call [vtable+0]` with the argument 1 (the scalar deleting destructor, RET 4), entered with EAX = the vtable pointer: slot 0 is
//    a NAKED EAX pass-through mock that logs ECX, the entry EAX and the argument and returns the entry EAX unchanged / partial / random, so a missing preload shows in the full EAX;
//  * afterwards the global is 0 (post-state), for the null and the non-null case.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00580260.cpp"

namespace {
uint32_t __cdecl F260_H(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0, self, arg);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void F260_Slot0() {           // __thiscall, RET 4
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        call F260_H
        add  esp, 12
        pop  edx
        ret  4
    }
}
} // namespace

LAB_TEST(0x00580260, 40, FUN_00580260) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00580260;
    lab::CallMocks cm;
    cm.mock(0x00580460, (void*)&lab::MockU32<0x00580460>::fn);
    cm.sites({0x00580266});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&F260_Slot0);
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        if (c.rng.below(4) == 0) sc.globalPtr(0x006B5E64, nullptr, 0);
        else sc.globalPtr(0x006B5E64, obj, sizeof obj);
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, a); }, [&] { return h2::impl::FUN_00580260(ecxv, nullptr, a); });
    }
}
