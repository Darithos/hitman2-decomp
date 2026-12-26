// Differential test: ZHM2MovementStand_GetAnims (0x0052AF60, thiscall without stack arguments, plain RET). The full EAX is compared: the result of the last embedded vcall. Own slot 22 (name lookup, one
// argument) and the embedded object's slot 0 (three arguments, the object lives at this+0x2F0 with its vtable pointer stored there) are NAKED mocks that log their entry EAX and sometimes return it
// unchanged, sometimes write AL / AX only, sometimes all of EAX (a missing preload shows in the call log and in the stored fields). Own slot 21 (one pointer argument) is a plain mock; direct mock 0x00458520.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2MovementStand_GetAnims.cpp"

namespace {
uint32_t g_out22_52af60 = 0, g_out0_52af60 = 0;
void PartialOut(uint32_t& out, uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: out = eaxIn; break;
        case 1: out = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        case 2: out = (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu); break;
        default: out = lab::ret32(); break;
    }
}
void __cdecl H22(void* ecxIn, uint32_t eaxIn, uint32_t name) {
    lab::rec(22, ecxIn, name, eaxIn);
    PartialOut(g_out22_52af60, eaxIn);
}
__declspec(naked) void M22() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H22
        add  esp, 12
        mov  eax, dword ptr [g_out22_52af60]
        ret  4
    }
}
void __cdecl H0(void* ecxIn, uint32_t eaxIn, uint32_t p, uint32_t idx, uint32_t f) {
    lab::rec(0, ecxIn, p, idx, f, eaxIn);
    PartialOut(g_out0_52af60, eaxIn);
}
__declspec(naked) void M0() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H0
        add  esp, 20
        mov  eax, dword ptr [g_out0_52af60]
        ret  12
    }
}
} // namespace

LAB_TEST(0x0052AF60, 310, ZHM2MovementStand_GetAnims) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0052AF60;
    alignas(16) uint8_t self[0x400];
    lab::MockVT selfvt, embvt;
    selfvt.set(22, (void*)&M22);
    selfvt.set(21, (void*)&lab::MockU32<21, void*>::fn);
    embvt.set(0, (void*)&M0);
    lab::Scene sc;
    sc.add(self, sizeof self);
    lab::CallMocks cm;
    cm.mock(0x00458520, (void*)&lab::MockU32<0x00458520>::fn);
    cm.sites({0x0052B03B});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, selfvt.slot);
        lab::putp(self, 0x2F0, embvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2MovementStand_GetAnims(self, nullptr); });
    }
}
