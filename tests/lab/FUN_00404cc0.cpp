// Differential test: FUN_00404cc0 (0x00404CC0) against the original code (__thiscall, key / default, RET 8). EAX compared in full.
// Mocks:
//   slot 19 (+0x4C) of this object's vtable: NAKED, 1 stack argument, RET 4 (the frame evidence + the real target 0x00404CF0 RET 4); logs ECX, the key, the entry
//     EAX (the vtable pointer in the original) and the entry EDX (the key); returns, like a real callee may, the entry EAX unchanged, only AL written, zero (a quarter
//     of the time: the default path) or a random value;
//   0x005A13FC (CRT atoi, __cdecl, plain RET, one argument; neither it nor atol 0x005A1371 reads ECX / EDX before writing them): __cdecl mock logging its argument
//     and returning a scripted full EAX. The real atoi never runs.
// Size 33 checked against the exe bytes with capstone: the last instruction is `ret 8` at 0x00404CDE (3 bytes), 0x00404CE1.. is nop padding.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00404cc0.cpp"

namespace {
uint32_t __cdecl t404cc0_H19(uint32_t eaxIn, uint32_t edxIn, void* self, uint32_t key) {
    lab::rec(0xBA000013u, self, key, eaxIn, edxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                     // returns without writing EAX (non-zero: the vtable pointer)
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return 0u;                                                        // not found: the default path
        default: return lab::ret32() | 1u;
    }
}
__declspec(naked) void t404cc0_M19() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push edx
        push eax
        call t404cc0_H19
        add  esp, 16
        ret  4
    }
}
uint32_t __cdecl t404cc0_MAtoi(uint32_t s) {
    lab::rec(0x005A13FCu, nullptr, s);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00404CC0, 33, FUN_00404cc0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00404CC0;
    lab::CallMocks cm;
    cm.mock(0x005A13FC, (void*)&t404cc0_MAtoi);
    cm.sites({0x00404CCF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(19, (void*)&t404cc0_M19);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t key = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key, d); }, [&] { return h2::impl::FUN_00404cc0(self, nullptr, key, d); });
    }
}
