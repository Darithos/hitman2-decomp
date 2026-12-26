// Differential test: CLevelControl02_LoadInit (0x004FA1F0, thiscall, plain RET) against the original code. 0x004206E0 (thiscall, FOUR stack arguments, RET 16; sites 0x004FA20F, 0x004FA238)
// is a NAKED partial-EAX mock: it logs ECX, the four arguments and the EAX it was entered with, and returns the entry EAX unchanged, or only AX replaced, or a random value. So a missing preload
// shows in the call log (first call: EAX = g_pSysInterface, second: the first result), and the word this+0x261 and the full EAX are compared. g_pSysInterface via lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CLevelControl02_LoadInit.cpp"

namespace {
uint32_t __cdecl H20E6(uint32_t eaxIn, void* ecx, uint32_t a, uint32_t b, uint32_t cc, uint32_t d) {
    lab::rec(0x004206E0, ecx, a, b, cc, d, eaxIn);
    const uint32_t x = lab::ret32();
    switch (x & 3u) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
        case 2: return (lab::ret32() & 0xFFFFFF00u) | (eaxIn & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M20E6() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call H20E6
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x004FA1F0, 79, CLevelControl02_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004FA1F0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M20E6);
    cm.sites({0x004FA20F, 0x004FA238});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl02_LoadInit(self, nullptr); });
    }
}
