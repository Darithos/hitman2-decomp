// Differential test: CLevelControl21_CharacterKilled (0x004FB190) against the original code. __thiscall, two stack arguments (RET 8). Global fixture: 0x006A8C64 (lab::SysIf).
// Direct calls mocked: 0x00506FB0 (RET 8, two stack arguments, result = EAX of the function when the ids differ) and 0x004206E0 (RET 16, four stack arguments 0x68CBE8, 0, 0x68CB98, 0x6F).
// The id compare (a1 against the dword at this+0x271) is driven equal (about a third of the cases), one bit apart and random. Slot 70 of the box object ([this+0x6E]) is a NAKED mock with
// `ret 12` (the real target 0x0043E4A0 takes THREE stack arguments: id, 0, 0) that logs ECX, the ENTRY EAX and the arguments and sometimes leaves EAX unwritten / writes only AL.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CLevelControl21_CharacterKilled.cpp"

namespace {
uint32_t Ck_PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl Ck_H70(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(70, self, a, b, d, eaxIn);
    return Ck_PartialEax(eaxIn);
}
__declspec(naked) void Ck_M70() {               // __thiscall, three stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call Ck_H70
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x004FB190, 89, CLevelControl21_CharacterKilled) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FB190;
    lab::CallMocks cm;
    cm.mock(0x00506FB0, (void*)&lab::MockU32<0x00506FB0, uint32_t, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004FB19E, 0x004FB1D5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtBox;
    vtBox.set(70, (void*)&Ck_M70);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x300];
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
        uint32_t id;
        std::memcpy(&id, self + 0x271, 4);
        uint32_t a1 = c.rng.u32();
        switch (c.rng.below(3)) {
            case 0: a1 = id; break;
            case 1: a1 = id ^ (1u << c.rng.below(32)); break;
            default: break;
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CLevelControl21_CharacterKilled(self, nullptr, a1, a2); });
    }
}
