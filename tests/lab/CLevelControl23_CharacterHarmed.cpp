// Differential test: CLevelControl23_CharacterHarmed (0x004FB970) against the original code. __thiscall, two stack arguments (RET 8). Global fixture: 0x006A8C64 (lab::SysIf, engine block +0x98).
// Direct calls mocked: 0x00507080 (RET 8, two stack arguments, result dead) and 0x004206E0 (RegisterZMsg, RET 16, four stack arguments 0x68CCC4, 0, 0x68CC98, 0x58; returns a random id).
// The box object ([this+0x6E]) has a vtable whose slot 72 is a NAKED mock with `ret 12` (the real target 0x0043E420 takes THREE stack arguments: obj, id, a1) that logs ECX, the ENTRY EAX
// (= the register call's result) and the arguments, and sometimes returns without writing EAX / writes only AL / writes all of EAX. The nested-call split (a1 pushed before the 0x004206E0
// pushes belongs to the vcall) is caught by the call log and the stack balance. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CLevelControl23_CharacterHarmed.cpp"

namespace {
uint32_t Ch_PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl Ch_H72(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(72, self, a, b, d, eaxIn);
    return Ch_PartialEax(eaxIn);
}
__declspec(naked) void Ch_M72() {               // __thiscall, three stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call Ch_H72
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x004FB970, 75, CLevelControl23_CharacterHarmed) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FB970;
    lab::CallMocks cm;
    cm.mock(0x00507080, (void*)&lab::MockU32<0x00507080, uint32_t, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004FB97F, 0x004FB9A6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtBox;
    vtBox.set(72, (void*)&Ch_M72);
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
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CLevelControl23_CharacterHarmed(self, nullptr, a1, a2); });
    }
}
