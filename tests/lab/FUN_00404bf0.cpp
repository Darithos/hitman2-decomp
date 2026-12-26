// Differential test: FUN_00404bf0 (0x00404BF0, __thiscall, no stack argument, plain RET; 132 bytes) against the original.
// g_pSysInterface (lab::SysIf): blk+0x189C = O (or null in 1 case of 5: the early return with EAX = g_pSysInterface). O: MockVT slot 58 +0xE8: a NAKED
// mock that pops 3 (frame evidence in the source header), logs ECX, the three arguments, EDX and its entry EAX, returns entry EAX / AL-patched / random
// (callee-EAX rule: the last call's result is the function's EAX).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00404bf0.cpp"

namespace {
typedef uint32_t(__thiscall* v4bf_Fn)(void*);
uint32_t __cdecl v4bf_V(uint32_t eaxIn, void* ecxIn, uint32_t edxIn, uint32_t x, uint32_t y, uint32_t z) {
    lab::rec(58, ecxIn, x, y, z, edxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void v4bf_M58() { __asm { push dword ptr [esp + 12]
                                            push dword ptr [esp + 12]
                                            push dword ptr [esp + 12]
                                            push edx
                                            push ecx
                                            push eax
                                            call v4bf_V
                                            add  esp, 24
                                            ret  12 } }
} // namespace

LAB_TEST(0x00404BF0, 132, FUN_00404bf0) {
    lab::MockVT ovt;
    ovt.set(58, (void*)&v4bf_M58);
    alignas(16) uint8_t self[0x100], o[0x10];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(o, 0, ovt.slot);
        if (c.rng.below(5) == 0) lab::put32(sys.blk, 0x189C, 0u);
        else lab::putp(sys.blk, 0x189C, o);
        lab::Both(c, sc, c.rng.u32(), [&] { return ((v4bf_Fn)0x00404BF0)(self); },
                  [&] { return h2::impl::FUN_00404bf0(self, nullptr); });
    }
}
