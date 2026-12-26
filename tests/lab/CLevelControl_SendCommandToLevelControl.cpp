// Differential test: CLevelControl_SendCommandToLevelControl (0x005084A0) against the original code. The box object at [this+0x6E] has a vtable whose slot 72 (+0x120) is a NAKED mock with
// `ret 12` (the real target 0x0043E420 takes THREE stack arguments: box, id, a1) that logs ECX, the ENTRY EAX (= the box pointer) and the three arguments and, like a real callee,
// sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX. The word at [this+0x72] is zero-extended into the second argument (the dword around it is random,
// so a dword read instead of a word read shows). The full EAX is compared.
#include "lab.h"
#include "../../src/game/CLevelControl_SendCommandToLevelControl.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H72(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(72, self, a, b, d, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M72() {                  // __thiscall, three stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call H72
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x005084A0, 29, CLevelControl_SendCommandToLevelControl) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005084A0;
    lab::MockVT vtBox;
    vtBox.set(72, (void*)&M72);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t box[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(box, sizeof box);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, box, sizeof box);
        lab::putp(self, 0x6E, box);
        lab::putp(box, 0, vtBox.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::CLevelControl_SendCommandToLevelControl(self, nullptr, a1); });
    }
}
