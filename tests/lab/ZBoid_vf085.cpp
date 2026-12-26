// Differential test: ZBoid_vf085 (0x004F6F50) against the original code (plain RET; EAX is 0, (r74 & ~0xFF) or the owner's vf28 result: the full EAX is compared).
//
// Mocked direct callees: 0x0047F300, 0x005BCC90 / 0x005BCC70 (fill a vec3 behind the pointer with floats), the eight "module" calls 0x004F86A0 4F8390 4F8200 4F7C40 4F8050 4F7E50 4F84E0 4F8BC0
// (log the pointer and the vec3 BY VALUE), 0x004F7210 (3 args), 0x004F7310 (4 args), 0x004F7500 (3 args, random full EAX). The owner (this->0x12B, unaligned) has two NAKED EAX pass-through
// slots: 29 (0x74) and 28 (0x70), both with one stack argument; like the real methods they sometimes return without writing EAX, sometimes only AL, sometimes a full random EAX.
// Real code (not mocked, pure x87): 0x005C1F50, 0x005C1F10, 0x005C1EF0. g_pSysInterface fixture (sysif.h). Run at FNLAB_PC=24, 53 and 64.
#include <float.h>
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf085.cpp"

namespace {
uint32_t bitsOf(float f) { uint32_t b; memcpy(&b, &f, 4); return b; }
uint32_t rndFbits() { return (lab::g_env.ret.u32() & 3) == 0 ? lab::specialF32q(lab::g_env.ret) : bitsOf(lab::g_env.ret.f(-50.0f, 50.0f)); }

uint32_t __fastcall M5BCC90(void* self, void*, uint32_t* p) {
    lab::rec(0x005BCC90u, self, (uint32_t)(uintptr_t)p);
    p[0] = rndFbits(); p[1] = rndFbits(); p[2] = rndFbits();
    return lab::ret32();
}
uint32_t __fastcall M5BCC70(void* self, void*, uint32_t* p) {
    lab::rec(0x005BCC70u, self, (uint32_t)(uintptr_t)p);
    p[0] = rndFbits(); p[1] = rndFbits(); p[2] = rndFbits();
    return lab::ret32();
}
template <unsigned A> struct Mod {
    static uint32_t __fastcall fn(void* self, void*, uint32_t* F) {
        lab::rec(A, self, (uint32_t)(uintptr_t)F, F[0], F[1], F[2]);
        return lab::ret32();
    }
};
// owner slots 29 / 28: naked __thiscall with one stack argument, EAX pass-through
uint32_t __cdecl H(unsigned slot, void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(slot, self, a[0]);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H29(void* self, uint32_t eaxIn, const uint32_t* a) { return H(29, self, eaxIn, a); }
uint32_t __cdecl H28(void* self, uint32_t eaxIn, const uint32_t* a) { return H(28, self, eaxIn, a); }
__declspec(naked) void M29() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H29
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void M28() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H28
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004F6F50, 573, ZBoid_vf085) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F6F50;
    lab::MockVT ovt;
    ovt.set(29, (void*)&M29);
    ovt.set(28, (void*)&M28);
    lab::CallMocks cm;
    cm.mock(0x0047F300, (void*)&lab::MockU32<0x0047F300>::fn);
    cm.mock(0x005BCC90, (void*)&M5BCC90);
    cm.mock(0x005BCC70, (void*)&M5BCC70);
    cm.mock(0x004F86A0, (void*)&Mod<0x004F86A0>::fn);
    cm.mock(0x004F8390, (void*)&Mod<0x004F8390>::fn);
    cm.mock(0x004F8200, (void*)&Mod<0x004F8200>::fn);
    cm.mock(0x004F7C40, (void*)&Mod<0x004F7C40>::fn);
    cm.mock(0x004F8050, (void*)&Mod<0x004F8050>::fn);
    cm.mock(0x004F7E50, (void*)&Mod<0x004F7E50>::fn);
    cm.mock(0x004F84E0, (void*)&Mod<0x004F84E0>::fn);
    cm.mock(0x004F8BC0, (void*)&Mod<0x004F8BC0>::fn);
    cm.mock(0x004F7210, (void*)&lab::MockU32<0x004F7210, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x004F7310, (void*)&lab::MockU32<0x004F7310, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x004F7500, (void*)&lab::MockU32<0x004F7500, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004F6F56, 0x004F6F86, 0x004F6F9B, 0x004F6FFD, 0x004F700F, 0x004F7021, 0x004F7033, 0x004F7045, 0x004F7057, 0x004F7069, 0x004F707B, 0x004F70A8, 0x004F70E4, 0x004F7125});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x280];
    alignas(16) uint8_t owner[0x80];
    alignas(16) uint8_t obj8[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(obj8, sizeof obj8);
    sys.declare(sc);
    static const unsigned vecOffs[] = {0x137, 0x14F, 0x177, 0x183, 0x18F, 0x19B, 0x1A7, 0x1B3, 0x235};
    static const unsigned flagD[] = {0x1C9, 0x221, 0x1DD, 0x1E9, 0x201, 0x209, 0x20D, 0x211, 0x241};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, obj8, sizeof obj8);
        sys.fill(c.rng);
        lab::putp(owner, 0, ovt.slot);
        lab::putp(owner, 8, obj8);
        const uint32_t op = (uint32_t)(uintptr_t)owner;
        memcpy(self + 0x12B, &op, 4);                                          // unaligned dword
        for (unsigned off : vecOffs)
            for (unsigned k = 0; k < 3; ++k) {
                uint32_t v = (c.rng.u32() & 3) == 0 ? lab::specialF32q(c.rng) : bitsOf(c.rng.f(-50.0f, 50.0f));
                memcpy(self + off + 4 * k, &v, 4);
            }
        for (unsigned off : flagD) { const uint32_t v = (c.rng.u32() % 3 == 0) ? 0u : c.rng.u32() | 1u; memcpy(self + off, &v, 4); }
        self[0x1BF] = (c.rng.u32() % 3 == 0) ? 0 : (uint8_t)(c.rng.u32() | 1);
        self[0x125] = (c.rng.u32() % 3 == 0) ? 0 : (uint8_t)(c.rng.u32() | 1);
        self[0x126] = (c.rng.u32() % 2 == 0) ? 0 : (uint8_t)(c.rng.u32() | 1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBoid_vf085(self, nullptr); });
    }
}
