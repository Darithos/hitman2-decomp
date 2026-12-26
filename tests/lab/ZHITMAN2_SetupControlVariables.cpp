// Differential test: ZHITMAN2_SetupControlVariables (0x00520AD0, RET 8) against the original code. The original is entered with a chosen EAX (lab::EaxThunk; the same value is passed as
// `entryEax`) because with a1 != 1 and a2 != 1 it returns the caller's EAX. The direct callee 0x00521180 (__thiscall, plain RET) is a NAKED mock that logs ECX and its entry EAX and returns
// it unchanged / with only AL written / fully (like the real callee, which can return without writing EAX). The virtual slot 225 (0x384; no stack argument) is mocked; g_pSysInterface
// (0x006A8C64) points either at the lab::SysIf block or INTO the object's own arena so that sys+0x38 == this+0xD7A (the alias path: no copy). a1 / a2 take the values 1, 0, 2, random.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_SetupControlVariables.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M521180() {              // __thiscall, no stack argument, plain RET
    __asm {
        push edx
        push eax
        push ecx
        push 0x00521180
        call H0
        add  esp, 12
        pop  edx
        ret
    }
}
uint32_t Pick(lab::Rng& r) {
    switch (r.below(5)) { case 0: return 1u; case 1: return 0u; case 2: return 2u; case 3: return 1u; default: return r.u32(); }
}
} // namespace

LAB_TEST(0x00520AD0, 59, ZHITMAN2_SetupControlVariables) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x00520AD0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00521180, (void*)&M521180);
    cm.sites({0x00520ADA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t arena[0x2000];
    lab::SysIf sys;
    lab::MockVT vt;
    vt.set(225, (void*)&lab::MockU32<225>::fn);                       // slot target 0x00471010: plain RET
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::putp(arena, 0, vt.slot);
        sys.fill(c.rng);
        const bool alias = c.rng.below(4) == 0;
        sc.globalPtr(0x006A8C64, alias ? (void*)(arena + 0xD7A - 0x38) : (void*)sys.blk, 0);
        const uint32_t a1 = Pick(c.rng), a2 = Pick(c.rng);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arena, a1, a2); }, [&] { return h2::impl::ZHITMAN2_SetupControlVariables(arena, k, a1, a2); });
    }
}
