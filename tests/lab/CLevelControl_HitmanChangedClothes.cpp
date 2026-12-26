// Differential test: CLevelControl_HitmanChangedClothes (0x00507B30) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine block is at +0x98).
// The direct call 0x004206E0 (RegisterZMsg: __thiscall, FOUR stack arguments, RET 16; logs ECX = engine and the four arguments 0x68DFB0, 0, 0x68DE9C, 0x34B) returns a random id.
// The box object ([this+0x6E]) has a vtable whose slot 70 (+0x118) is a NAKED mock with `ret 12` (the real target 0x0043E4A0 takes THREE stack arguments: id, 0, 0) that logs ECX, the
// ENTRY EAX (= the register call's result) and all three arguments, and, like a real callee, sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX.
// The nested-call trap (the two `push 0` belong to the vcall, not to 0x004206E0) is caught by the log and by the stack balance. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CLevelControl_HitmanChangedClothes.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H70(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(70, self, a, b, d, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M70() {                  // __thiscall, three stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call H70
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x00507B30, 60, CLevelControl_HitmanChangedClothes) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00507B30;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00507B5A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtBox;
    vtBox.set(70, (void*)&M70);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t box[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(box, sizeof box);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, box, sizeof box);
        sys.fill(c.rng);
        lab::putp(self, 0x6E, box);
        lab::putp(box, 0, vtBox.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl_HitmanChangedClothes(self, nullptr); });
    }
}
