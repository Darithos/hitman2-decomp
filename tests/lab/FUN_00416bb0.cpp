// Differential test: FUN_00416bb0 (0x00416BB0) against the original code (__thiscall, one stack arg, RET 4).
// Mocks: 0x00413F30 (site 0x00416BB9) and 0x0042BE60 (site 0x00416BC7): MockU32 with one argument each (both RET 4, both read ECX first; logs ECX);
// slot 59 of this's vtable: MockVoid, no argument; slot 60: NAKED, no argument, logs ECX and the entry EAX (the vtable pointer in the original), returns the
// entry EAX unchanged / only AL written / random.
// Size 53 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x00416BE2 (3 bytes); 0x00416BE5.. is nop padding.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00416bb0.cpp"

namespace {
uint32_t __cdecl t416bb0_H60(void* self, uint32_t eaxIn) {
    lab::rec(60, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t416bb0_M60() {
    __asm {
        push eax
        push ecx
        call t416bb0_H60
        add  esp, 8
        ret
    }
}
}

LAB_TEST(0x00416BB0, 53, FUN_00416bb0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00416BB0;
    lab::CallMocks cm;
    cm.mock(0x00413F30, (void*)&lab::MockU32<0x00413F30, uint32_t>::fn);
    cm.mock(0x0042BE60, (void*)&lab::MockU32<0x0042BE60, uint32_t>::fn);
    cm.sites({0x00416BB9, 0x00416BC7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(59, (void*)&lab::MockVoid<59>::fn);
    vt.set(60, (void*)&t416bb0_M60);
    alignas(16) uint8_t self[0x20], p[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_00416bb0(self, nullptr, p); });
    }
}
