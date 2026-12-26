// Differential test: FUN_0054fee0 (0x0054FEE0) against the original code: `if (code == 0x105) 0x0054FF10(this)` (__thiscall, RET 0), then `return 0x0054C6C0(this, code)` (__thiscall, RET 4).
// The original never writes EAX before its last call, so it is entered through lab::EaxThunk with a random EAX (also passed as `entryEax`); both callees are NAKED EAX pass-throughs that
// log ECX / argument / entry EAX and often return the EAX they were entered with. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0054fee0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl HA(uint32_t ecx, uint32_t eaxIn) {      // 0x0054FF10
    lab::rec(0x0054FF10, (void*)ecx, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void MA() {       // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call HA
        add  esp, 8
        ret
    }
}
uint32_t __cdecl HB(uint32_t ecx, uint32_t eaxIn, uint32_t a) {    // 0x0054C6C0
    lab::rec(0x0054C6C0, (void*)ecx, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void MB() {       // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HB
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0054FEE0, 34, FUN_0054fee0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0054FEE0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0054FF10, (void*)&MA);
    cm.mock(0x0054C6C0, (void*)&MB);
    cm.sites({0x0054FEF0, 0x0054FEF8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t code = (c.rng.below(2) == 0) ? 0x105u : (c.rng.below(4) == 0 ? 0x104u + 2 * c.rng.below(2) : c.rng.u32());
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, code); }, [&] { return h2::impl::FUN_0054fee0(self, k, code); });
    }
}
