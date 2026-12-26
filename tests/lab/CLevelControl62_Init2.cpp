// Differential test: CLevelControl62_Init2 (0x00501130, thiscall, no stack argument, plain RET). Direct mocks: 0x00506310 (site 0x00501134, ECX = this) and 0x00422260 (site 0x00501144, reads no
// ECX, logs ECX = [sys]+0x98, returns the mock object `o`). `o` slot 8 and slot 19 (two stack arguments each, RET 8) are NAKED pass-throughs logging ECX, both arguments and the entry EAX
// (slot 8: the object; slot 19: o's vtable pointer) and returning the entry EAX / AL replaced / random; this slot 47 (one stack argument, RET 4) is the same kind of mock and must be
// entered with EAX = slot 19's result (the original does not reload EAX). Global fixture 0x006A8C64 = lab::SysIf. The value stored at this+0x261 and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CLevelControl62_Init2.cpp"

namespace {
uint8_t* g_o = nullptr;
void* __fastcall M422260(void* ecx, void*) { lab::rec(0x00422260u, ecx); return g_o; }
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H2a(uint32_t id, void* ecxIn, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(id, ecxIn, a1, a2, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M8() {
    __asm {
        push edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        push 8
        call H2a
        add  esp, 20
        pop  edx
        ret  8
    }
}
__declspec(naked) void M19() {
    __asm {
        push edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        push 19
        call H2a
        add  esp, 20
        pop  edx
        ret  8
    }
}
uint32_t __cdecl H47(void* ecxIn, uint32_t eaxIn, uint32_t a1) {
    lab::rec(47, ecxIn, a1, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M47() {
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H47
        add  esp, 12
        pop  edx
        ret  4
    }
}
} // namespace

LAB_TEST(0x00501130, 82, CLevelControl62_Init2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00501130;
    lab::CallMocks cm;
    cm.mock(0x00506310, (void*)&lab::MockU32<0x00506310>::fn);
    cm.mock(0x00422260, (void*)&M422260);
    cm.sites({0x00501134, 0x00501144});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t o[0x40];
    g_o = o;
    lab::MockVT vtSelf, vtO;
    vtSelf.set(47, (void*)&M47);
    vtO.set(8, (void*)&M8);
    vtO.set(19, (void*)&M19);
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl62_Init2(self, nullptr); });
    }
}
