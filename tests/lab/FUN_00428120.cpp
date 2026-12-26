// Differential test: FUN_00428120 (0x00428120) against the original code (__thiscall, one stack arg, RET 4).
// Mocks: 0x00428670 (site 0x00428137) MockU32 with two arguments (its chain ends in 0x005B06D0 `ret 8`; logs ECX = this->0x18); slot 18 of the object in the global
// 0x006A8C58: NAKED, 3 stack args, RET 0xC, logs ECX, the 3 args, the entry EAX (0x00428670's result in the original) and the entry EDX (the vtable pointer);
// returns the entry EAX unchanged / only AL written / random.
// Global: 0x006A8C58 (pointer: Scene::globalPtr to a mock object with a MockVT).
// Size 51 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x00428150 (3 bytes); 0x00428153.. is nop padding.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428120.cpp"

namespace {
uint32_t __cdecl t428120_H18(const uint32_t* a, uint32_t edxIn, uint32_t eaxIn, void* self) {
    lab::rec(18, self, a[0], a[1], a[2], eaxIn, edxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t428120_M18() {
    __asm {
        push ecx
        push eax
        push edx
        lea  eax, [esp + 16]
        push eax
        call t428120_H18
        add  esp, 16
        ret  12
    }
}
}

LAB_TEST(0x00428120, 51, FUN_00428120) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00428120;
    lab::CallMocks cm;
    cm.mock(0x00428670, (void*)&lab::MockU32<0x00428670, uint32_t, uint32_t>::fn);
    cm.sites({0x00428137});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&t428120_M18);
    alignas(16) uint8_t self[0x20], p[0x20], q[0x20], gobj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    sc.add(q, sizeof q);
    sc.globalPtr(0x006A8C58, gobj, sizeof gobj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, q, sizeof q);
        lab::fill(c.rng, gobj, sizeof gobj);
        lab::putp(gobj, 0, vt.slot);
        lab::putp(p, 0xC, q);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); },
                  [&] { return h2::impl::FUN_00428120(self, nullptr, (uint32_t)(uintptr_t)p); });
    }
}
