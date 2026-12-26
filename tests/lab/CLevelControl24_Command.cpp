// Differential test: CLevelControl24_Command (0x004FC140) against the original code. __thiscall, two stack arguments (RET 8). Global fixture: 0x006A8C64 (lab::SysIf).
// The 16-bit id compare (low word of a1 against the word at this+0x261) is driven equal (random upper half), one bit apart and random. Direct calls mocked: 0x004206E0 (RET 16, four stack
// arguments 0x68CDEC, 0, 0x68CDC0, 0x19) and 0x005063E0 (RET 8, two stack arguments a1 / a2, its result is the function's EAX). Slot 72 of the box object ([this+0x6E]) is a NAKED mock with
// `ret 12` (the real target 0x0043E420 takes THREE stack arguments: obj, id, 0) that logs ECX, the entry EAX and the arguments.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CLevelControl24_Command.cpp"

namespace {
uint32_t __cdecl Cc_H72(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(72, self, a, b, d, eaxIn);
    return lab::ret32();
}
__declspec(naked) void Cc_M72() {               // __thiscall, three stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call Cc_H72
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x004FC140, 89, CLevelControl24_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FC140;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005063E0, (void*)&lab::MockU32<0x005063E0, uint32_t, uint32_t>::fn);
    cm.sites({0x004FC176, 0x004FC18F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtBox;
    vtBox.set(72, (void*)&Cc_M72);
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
        uint16_t w;
        std::memcpy(&w, self + 0x261, 2);
        uint32_t a1 = c.rng.u32();
        switch (c.rng.below(3)) {
            case 0: a1 = (a1 & 0xFFFF0000u) | w; break;
            case 1: a1 = (a1 & 0xFFFF0000u) | (uint16_t)(w ^ (1u << c.rng.below(16))); break;
            default: break;
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CLevelControl24_Command(self, nullptr, a1, a2); });
    }
}
