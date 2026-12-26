// Differential test: ZBUTTON_vf082 (0x004BEB40) against the original code. Lab v2 + global fixture g_pSysInterface (0x006A8C64, via sysif.h).
//   * the manager object at [sys+0x189C] is a mock object with vtable slots 25 (+0x64, 1 stack arg, RET 4) and 24 (+0x60, 2 stack args, RET 8): NAKED pass-throughs that log ECX
//     and every argument and return their ENTRY EAX unchanged half of the time. The original has EAX = 0 at the slot-25 call and EAX = sys (the global's value) at both slot-24
//     calls; the results flow into this->0xAC / 0xB0 (compared as memory) and into the tail jump;
//   * the tail jump (site 0x004BEBC3) to 0x004BF0B0 (RET 0, ECX = this) is mocked by a naked pass-through too: EAX at the jump is checked through the full EAX comparison;
//   * all four combinations of this->0xAC / 0xB0 (zero / non-zero) and the null manager are driven.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZBUTTON_vf082.cpp"

namespace {
uint32_t __cdecl H0(void* self, uint32_t eaxIn) {
    lab::rec(0x004BF0B0u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock4BF0B0() {
    __asm {
        push eax
        push ecx
        call H0
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H25(void* self, uint32_t eaxIn, uint32_t a0) {
    lab::rec(25u, self, a0);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock25() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H25
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H24(void* self, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
    lab::rec(24u, self, a0, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock24() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H24
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x004BEB40, 136, ZBUTTON_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BEB40;
    lab::CallMocks cm;
    cm.mock(0x004BF0B0, (void*)&Mock4BF0B0);
    cm.sites({0x004BEBC3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT mvt;
    mvt.set(25, (void*)&Mock25);
    mvt.set(24, (void*)&Mock24);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t mgr[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        if (i % 7 == 6) lab::put32(sys.blk, 0x189C, 0);                          // no manager
        else lab::putp(sys.blk, 0x189C, mgr);
        const unsigned combo = (unsigned)(i % 4);
        lab::put32(self, 0xAC, (combo & 1) ? c.rng.u32() | 1u : 0u);
        lab::put32(self, 0xB0, (combo & 2) ? c.rng.u32() | 1u : 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBUTTON_vf082(self, nullptr); });
    }
}
