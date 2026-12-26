// Differential test: ZBUTTON_vf210 (0x004BEDC0) against the original code. Lab v2 + global fixture g_pSysInterface (0x006A8C64, via sysif.h).
//   `jmp 0x00441300` (site 0x004BEDDB) is mocked by a NAKED pass-through with the callee's real convention (RET 4, ECX loaded): it logs ECX and the stack argument and returns
//   its ENTRY EAX (= sys, which the original has in EAX at the jump) unchanged half of the time, so the test fails when the reimplementation does not preload EAX.
//   Both paths are driven: [sys+0x189C] == 0 (returns sys itself) and != 0 (tail call with ECX = [[sys+0x98]+0xAD8]).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZBUTTON_vf210.cpp"

namespace {
uint32_t __cdecl H(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x00441300u, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock441300() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BEDC0, 35, ZBUTTON_vf210) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BEDC0;
    lab::CallMocks cm;
    cm.mock(0x00441300, (void*)&Mock441300);
    cm.sites({0x004BEDDB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (i & 1) lab::put32(sys.blk, 0x189C, 0);
        else lab::put32(sys.blk, 0x189C, c.rng.u32() | 1u);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZBUTTON_vf210(self, nullptr, a1); });
    }
}
