// Differential test: ZHM2MovementBaseMove_GetAnims (0x00529CA0, thiscall without stack arguments, plain RET). The full EAX is compared: the result of the last vf22 call.
// Own slots 22 (name lookup) and 21 (register &field), one argument each, and slot 0 of the four embedded lists at this+0x20 / +0x94 / +0x4E0 / +0x108 (three arguments: &field, index,
// 1.0f) are NAKED mocks that log ECX, the arguments and their entry EAX, and return the entry EAX unchanged, with only AL / AX replaced, or a new value: a call entered with the wrong EAX
// shows in the call log, the stored fields and the result. Direct mock 0x00458F70 (thiscall, RET).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2MovementBaseMove_GetAnims.cpp"

namespace {
uint32_t g_out_529ca0 = 0;
void PartialOut_529ca0(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: g_out_529ca0 = eaxIn; break;
        case 1: g_out_529ca0 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        case 2: g_out_529ca0 = (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu); break;
        default: g_out_529ca0 = lab::ret32(); break;
    }
}
void __cdecl H1_529ca0(uint32_t slot, void* ecxIn, uint32_t eaxIn, uint32_t a) {
    lab::rec(slot, ecxIn, a, eaxIn);
    PartialOut_529ca0(eaxIn);
}
void __cdecl H3_529ca0(void* ecxIn, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(0, ecxIn, a, b, c3, eaxIn);
    PartialOut_529ca0(eaxIn);
}
__declspec(naked) void M22_529ca0() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 22
        call H1_529ca0
        add  esp, 16
        mov  eax, dword ptr [g_out_529ca0]
        ret  4
    }
}
__declspec(naked) void M21_529ca0() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 21
        call H1_529ca0
        add  esp, 16
        mov  eax, dword ptr [g_out_529ca0]
        ret  4
    }
}
__declspec(naked) void M0_529ca0() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H3_529ca0
        add  esp, 20
        mov  eax, dword ptr [g_out_529ca0]
        ret  12
    }
}
} // namespace

LAB_TEST(0x00529CA0, 1709, ZHM2MovementBaseMove_GetAnims) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00529CA0;
    alignas(16) static uint8_t self[0x800];
    static lab::MockVT selfvt, listvt;
    selfvt.set(22, (void*)&M22_529ca0);
    selfvt.set(21, (void*)&M21_529ca0);
    listvt.set(0, (void*)&M0_529ca0);
    lab::Scene sc;
    sc.add(self, sizeof self);
    lab::CallMocks cm;
    cm.mock(0x00458F70, (void*)&lab::MockU32<0x00458F70>::fn);
    cm.sites({0x00529CA6});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    for (int i = 0; i < 3000; ++i) {
        if (i == 400) c.traced = 3000;   // REDUCED single-step tracing: only the first 400 of 3,000 iterations are single-stepped (coverage, register check), the rest are plain compares; a traced case (141 mocked calls) takes ~0.1 s, 3,000 traced cases exceed the host's 180 s watchdog (HANG). The function is straight-line: every traced case runs every instruction.
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, selfvt.slot);
        lab::putp(self, 0x20, listvt.slot);
        lab::putp(self, 0x94, listvt.slot);
        lab::putp(self, 0x108, listvt.slot);
        lab::putp(self, 0x4E0, listvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2MovementBaseMove_GetAnims(self, nullptr); });
    }
}
