// Differential test: CLevelControl63_CharacterKilled (0x005018B0, thiscall, RET 8) against the original code. 0x00506FB0 (RET 8, two stack arguments; site 0x005018BE) and 0x00424330
// (RET 4, ECX = [sys]+0x98, one argument; site 0x005018D0; returns the mock object `o`) are direct mocks. `o` slot 9 (no arguments) and this slot 58 (one argument, RET 4) are NAKED
// pass-throughs that log their ECX / entry EAX / argument and return the entry EAX / AL replaced / random. Both branches of `cmp a,[this+0x275]` are driven (a is set equal to the
// dword at this+0x275 in a third of the iterations). Global fixture 0x006A8C64 = lab::SysIf. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CLevelControl63_CharacterKilled.cpp"

namespace {
uint8_t* g_o = nullptr;
void* __fastcall M424330(void* ecx, void*, uint32_t a) { lab::rec(0x00424330u, ecx, a); return g_o; }
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H9(void* ecxIn, uint32_t eaxIn) {
    lab::rec(9, ecxIn, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M9() {                // __thiscall, no stack argument
    __asm {
        push edx
        push eax
        push ecx
        call H9
        add  esp, 8
        pop  edx
        ret
    }
}
uint32_t __cdecl H58(void* ecxIn, uint32_t eaxIn, uint32_t a1) {
    lab::rec(58, ecxIn, a1, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M58() {               // __thiscall, one stack argument, RET 4
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H58
        add  esp, 12
        pop  edx
        ret  4
    }
}
} // namespace

LAB_TEST(0x005018B0, 72, CLevelControl63_CharacterKilled) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005018B0;
    lab::CallMocks cm;
    cm.mock(0x00506FB0, (void*)&lab::MockU32<0x00506FB0, uint32_t, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x005018BE, 0x005018D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t o[0x40];
    g_o = o;
    lab::MockVT vtSelf, vtO;
    vtSelf.set(58, (void*)&M58);
    vtO.set(9, (void*)&M9);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(o, 0, vtO.slot);
        const uint32_t a = c.rng.u32();
        const uint32_t b = c.rng.u32();
        if (i % 3 != 0) lab::put32(self, 0x275, a);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::CLevelControl63_CharacterKilled(self, nullptr, a, b); });
    }
}
