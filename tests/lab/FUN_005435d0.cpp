// Differential test: FUN_005435d0 (0x005435D0, _atexit destructor of a guarded static) against the original code (no stack argument, plain RET, ECX unread). The guard byte global
// 0x006B0284 is declared (1 byte, random, bit 0 set half the time). The tail-jump target 0x005B28D0 (__thiscall, no stack argument, plain RET) is mocked at the jmp site 0x005435E9:
// the mock logs ECX (must be the ADDRESS 0x006B0288) and returns a random full EAX (the real target writes EAX at its first instruction). The original is entered with a random EAX
// (lab::EaxThunk); the same value is passed as `entryEax`, and OUR function is entered with a different junk EAX (rule (bf)) through a naked caller. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005435d0.cpp"

namespace {
void* FUN_005435d0_mine = (void*)&h2::impl::FUN_005435d0;
// __fastcall(junk in ECX, entryEax in EDX): EAX = junk, ECX = junk, EDX = entryEax, then call ours.
__declspec(naked) uint32_t __fastcall FUN_005435d0_CallMine(uint32_t /*junk*/, uint32_t /*k*/) {
    __asm {
        mov  eax, ecx
        call dword ptr [FUN_005435d0_mine]
        ret
    }
}
} // namespace

LAB_TEST(0x005435D0, 31, FUN_005435d0) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x005435D0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005B28D0, (void*)&lab::MockU32<0x005B28D0>::fn);       // __thiscall, plain RET
    cm.sites({0x005435E9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006B0284, 1);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        sc.randomizeGlobals(c.rng);
        const uint32_t k = c.rng.u32();
        const uint32_t junk = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return FUN_005435d0_CallMine(junk, k); });
    }
}
