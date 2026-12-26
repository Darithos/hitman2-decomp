// Differential test: FUN_0053c1e0 (0x0053C1E0, thiscall, RET 4; full EAX compared) against the original code.
// Mocks (thiscall RET 4 on the stream `s`, ECX logged, the argument logged): 0x0042BDC0, 0x0042BFF0, 0x0042BF00, 0x0042C0B0. The stream's slot 4 (+0x10, two
// stack arguments: pointer, count) logs both and the 3 bytes behind the pointer. The embedded object at this+0xCDA has a mock vtable whose slot 0 is a NAKED
// pass-through (thiscall RET 4): half of the time it returns its ENTRY EAX unchanged (a callee that does not write EAX), otherwise a random EAX; the original
// enters it with EAX = the vtable pointer, so the full-EAX compare checks the preload thunk.
// Post-state: this (bit 6 of this[8] cleared) and the stream block.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0053c1e0.cpp"

namespace {
uint32_t __fastcall f53c1e0_S4(void* self, void*, const uint8_t* p, uint32_t n) {
    lab::rec(4, self, p, n, p[0], p[1], p[2]);
    return lab::ret32();
}
uint32_t __cdecl f53c1e0_H0(void* ecxv, uint32_t a1, uint32_t eaxIn) {
    lab::rec(1000, ecxv, a1);
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void f53c1e0_S0() {      // __thiscall, one stack argument, RET 4
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call f53c1e0_H0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0053C1E0, 462, FUN_0053c1e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0053C1E0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, uint32_t>::fn);
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.mock(0x0042C0B0, (void*)&lab::MockU32<0x0042C0B0, uint32_t>::fn);
    cm.sites({0x0053C1F9, 0x0053C204, 0x0053C212, 0x0053C220, 0x0053C22E, 0x0053C23C, 0x0053C24A, 0x0053C258, 0x0053C266, 0x0053C274,
              0x0053C282, 0x0053C290, 0x0053C29E, 0x0053C2AC, 0x0053C2BA, 0x0053C2C8, 0x0053C2D6, 0x0053C2E4, 0x0053C2F2, 0x0053C300,
              0x0053C30E, 0x0053C31C, 0x0053C32A, 0x0053C338, 0x0053C35A, 0x0053C368, 0x0053C376, 0x0053C38B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT svt, ovt;
    svt.set(4, (void*)&f53c1e0_S4);
    ovt.set(0, (void*)&f53c1e0_S0);
    alignas(16) uint8_t self[0xE00];
    alignas(16) uint8_t S[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(S, sizeof S);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, S, sizeof S);
        lab::putp(S, 0, svt.slot);
        lab::putp(self, 0xCDA, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, S); }, [&] { return h2::impl::FUN_0053c1e0(self, nullptr, S); });
    }
}
