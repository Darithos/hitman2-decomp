// Differential test: CLevelControl_End (0x004FC5E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine block is at +0x98). Direct calls mocked at
// their sites: 0x00506310 (the base end handler, __thiscall, RET 0, logs ECX = this) and 0x00422260 (GetGlobalCom, __thiscall RET 0, ECX unused, returns the "com" object). The com object's
// slot 8 (+0x20) is a NAKED mock with `ret 8` (SetVal, 0x005B0B20) that logs ECX, the ENTRY EAX and both stack arguments (the addresses 0x0068C708 / 0x0068CEB4) and, like a real
// callee, sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX: the full EAX compared is only right if the reimplementation enters the slot with
// EAX = com (a missing preload shows up in the call log as a different entry EAX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CLevelControl_End.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H8(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(8, self, a, b, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M8() {                   // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H8
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x004FC5E0, 39, CLevelControl_End) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004FC5E0;
    lab::CallMocks cm;
    cm.mock(0x00506310, (void*)&lab::MockU32<0x00506310>::fn);
    cm.mock(0x00422260, (void*)&lab::MockPtr<0x00422260>::fn);
    cm.sites({0x004FC5E0, 0x004FC5F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(8, (void*)&M8);
    vtB.set(8, (void*)&M8);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t comA[0x40];
    alignas(16) uint8_t comB[0x40];
    lab::g_retPtrs = {comA, comB};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(comA, sizeof comA);
    sc.add(comB, sizeof comB);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, comA, sizeof comA);
        lab::fill(c.rng, comB, sizeof comB);
        sys.fill(c.rng);
        lab::putp(comA, 0, vtA.slot);
        lab::putp(comB, 0, vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl_End(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
