// Differential test: FUN_0057a310 (0x0057A310, plain RET, ECX not read): if the global 0x006B5BA4 holds an object: clear the method table (0x0057A500, mocked at the call site 0x0057A31A:
// cdecl, no argument, writes all of EAX), delete the object through vtable slot 0 (`push 1 ; call [eax]`, a NAKED mock that returns its entry EAX (= the vtable pointer) unchanged / with only
// AL replaced / random and pops its argument); then null the global. With the global null at entry NOTHING writes EAX: the original runs through lab::EaxThunk with a random entry EAX and ours
// gets the same value as `entryEax`; the full EAX is compared.
// The re-read of the global after 0x0057A500 cannot be told from a single read here: the real 0x0057A500 never touches 0x006B5BA4 and a mock must not either.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0057a310.cpp"

namespace {
uint32_t __cdecl M57A500_57a310() {              // plain RET, no argument: ECX is not read by the real function, so nothing of it is logged
    lab::rec(0x0057A500, nullptr);
    return lab::ret32();
}
uint32_t __cdecl H0_57a310(void* ecxv, uint32_t eaxIn, uint32_t flag) {
    lab::rec(0, ecxv, flag, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M0_57a310() {              // slot 0: scalar deleting destructor, __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H0_57a310
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0057A310, 42, FUN_0057a310) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x0057A310);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0057A500, (void*)&M57A500_57a310);
    cm.sites({0x0057A31A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&M0_57a310);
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
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0057a310(nullptr, k); });
    }
}
