// Differential test: FUN_0057a2e0 (0x0057A2E0, RET 4, ECX/EDX not read): clear the method table (0x0057A500, mocked at the call site 0x0057A2E6: cdecl, no argument, writes all of EAX), then
// delete the object in the global 0x006B5BA4 through its vtable slot 0 (`push 1 ; call [eax]`, mocked by a NAKED mock that returns its entry EAX (= the vtable pointer) unchanged / with only
// AL replaced / random and pops its one argument), then null the global. The global is a pointer fixture (an object, or null for the no-object path); the result is compared in full.
// The re-read of the global after 0x0057A500 cannot be told from a single read here: the real 0x0057A500 never touches 0x006B5BA4 and a mock must not either.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0057a2e0.cpp"

namespace {
uint32_t __cdecl M57A500_57a2e0() {              // plain RET, no argument: ECX is not read by the real function, so nothing of it is logged
    lab::rec(0x0057A500, nullptr);
    return lab::ret32();
}
uint32_t __cdecl H0_57a2e0(void* ecxv, uint32_t eaxIn, uint32_t flag) {
    lab::rec(0, ecxv, flag, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M0_57a2e0() {              // slot 0: scalar deleting destructor, __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H0_57a2e0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0057A2E0, 40, FUN_0057a2e0) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x0057A2E0;
    lab::CallMocks cm;
    cm.mock(0x0057A500, (void*)&M57A500_57a2e0);
    cm.sites({0x0057A2E6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&M0_57a2e0);
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.globalPtr(0x006B5BA4, obj[0], 0);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::putp(obj[0], 0, vt.slot);
        lab::putp(obj[1], 0, vt.slot);
        const uint32_t pick = c.rng.below(4);
        sc.globalPtr(0x006B5BA4, pick == 0 ? nullptr : (pick == 1 ? obj[1] : obj[0]), 0);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1); }, [&] { return h2::impl::FUN_0057a2e0(nullptr, nullptr, a1); });
    }
}
