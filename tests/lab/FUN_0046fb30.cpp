// Differential test: FUN_0046fb30 (0x0046FB30, __thiscall, one stack argument, RET 4) against the original code. The original runs with a chosen entry EAX (lab::EaxThunk); the same value is passed as
// `entryEax`; the full EAX is compared.
//  * 0x0046FE10 (`mov al,[ecx] ; ret`: __thiscall, no stack argument, writes ONLY AL) is a NAKED mock that logs ECX and its entry EAX, and returns the entry EAX with AL replaced by a byte that is
//    zero about a third of the time (the branch the original tests), sometimes the entry EAX unchanged, sometimes a random full EAX.
//  * 0x0046FE40 (the callback pass: __thiscall, one stack argument, RET 4, EAX at the call = the argument) is a NAKED pass-through mock that logs ECX, the argument and its entry EAX and returns the
//    entry EAX unchanged / with only AL replaced / random: a missing preload in the reimplementation shows up in the call log and in the full-EAX compare.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0046fb30.cpp"

namespace {
uint32_t __cdecl HFE10(void* self, uint32_t eaxIn) {
    lab::rec(0x0046FE10, self);
    lab::g_env.log.push_back(eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: return eaxIn;
        case 1: return lab::ret32();
        case 2: case 3: return eaxIn & 0xFFFFFF00u;                                    // AL = 0
        default: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu) | 1u;          // AL != 0
    }
}
__declspec(naked) void MFE10() { __asm push eax __asm push ecx __asm call HFE10 __asm add esp, 8 __asm ret }

uint32_t __cdecl HFE40(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x0046FE40, self, a1);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MFE40() { __asm push dword ptr [esp + 4] __asm push eax __asm push ecx __asm call HFE40 __asm add esp, 12 __asm ret 4 }
} // namespace

LAB_TEST(0x0046FB30, 28, FUN_0046fb30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0046FB30);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0046FE10, (void*)&MFE10);
    cm.mock(0x0046FE40, (void*)&MFE40);
    cm.sites({0x0046FB33, 0x0046FB43});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_0046fb30(self, k, a1); });
    }
}
