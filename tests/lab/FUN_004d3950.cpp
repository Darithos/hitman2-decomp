// Differential test: FUN_004d3950 (0x004D3950, __thiscall, no stack argument, plain RET) against the original code. It loads p = [this+0x72]; for p != 0 it calls operator delete
// 0x004029D0 (__cdecl, one argument, plain RET) with EAX = p and returns whatever EAX that call leaves; for p == 0 EAX = 0. The delete call is mocked by a NAKED __cdecl pass-through that
// logs its argument and the entry EAX and sometimes returns without writing EAX, sometimes writes only AL, sometimes all of EAX, so a missing EAX preload shows up. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d3950.cpp"

namespace {
uint32_t __cdecl H29D0(uint32_t eaxIn, uint32_t p) {
    lab::rec(0x004029D0, nullptr, p, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M29D0() {          // __cdecl (p), plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call H29D0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004D3950, 15, FUN_004d3950) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D3950;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&M29D0);
    cm.sites({0x004D3958});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x72, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004d3950(self, nullptr); });
    }
}
