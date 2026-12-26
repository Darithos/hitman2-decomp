// Differential test: FUN_00531db0 (0x00531DB0, thiscall, no stack argument, plain RET) against the original code. g_pSysInterface (0x006A8C64) is the lab::SysIf fixture; the object at
// [sys + 0x1704] is a test block whose dword at +0x1218 is the count (random). 0x004DFA10 (__cdecl, one stack argument, plain RET; site 0x00531DCE) is mocked by a NAKED pass-through
// that logs the argument and the EAX it is entered with (the count) and returns it unchanged / with only AL replaced / random: a missing EAX preload shows in the log and in the result.
// The mock leaves memory alone; the object's fields at +0x238/+0x23C/+0x240 are compared by the post-state. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00531db0.cpp"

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
uint32_t __cdecl HDFA10(uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x004DFA10u, nullptr, arg, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void MDFA10() {               // __cdecl, one stack argument, plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call HDFA10
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00531DB0, 60, FUN_00531db0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00531DB0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MDFA10);
    cm.sites({0x00531DCE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x280];
    alignas(16) uint8_t obj[0x1300];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x1704, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00531db0(self, nullptr); });
    }
}
