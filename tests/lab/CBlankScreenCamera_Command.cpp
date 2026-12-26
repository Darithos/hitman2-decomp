// Differential test: CBlankScreenCamera_Command (0x004E9980, __thiscall(msg, data), RET 8) against the original code. g_pSysInterface = the lab::SysIf fixture.
// Direct callees mocked (all log ECX): 0x00422270 (thiscall RET 0: returns the scene com block N), 0x00424330 (thiscall RET 4: returns the camera block G), 0x00424310 (thiscall RET 4:
// random full EAX), 0x004206E0 (thiscall RET 16: NAKED mock that logs ECX, the four arguments and its entry EAX and returns either that entry EAX, a low-byte write or a random value),
// 0x004C4B00 (thiscall RET 8, the base handler: random full EAX). N slot 34 (2 args: logs the content of the out ref, writes a random ref), G slot 140 (+0x230, 0 args: NAKED
// pass-through that logs its entry EAX and sometimes returns it), G slot 155 (+0x26C, 1 arg), O = [this+0x6E] slot 71 (+0x11C, 3 args). msg's low word is set to each of the four
// ids (upper bits random) or to a value that matches none; the 0x86 path writes through data (a test block). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CBlankScreenCamera_Command.cpp"

namespace {
uint8_t *gBsc_n = nullptr, *gBsc_g = nullptr;
uint32_t bsc_Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl bsc_H06E0(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    lab::rec(0x004206E0, self, a, b, d, e, eaxIn);
    return bsc_Partial(eaxIn);
}
__declspec(naked) void bsc_M06E0() { __asm { push dword ptr [esp + 16]
                                              push dword ptr [esp + 16]
                                              push dword ptr [esp + 16]
                                              push dword ptr [esp + 16]
                                              push ecx
                                              push eax
                                              call bsc_H06E0
                                              add  esp, 24
                                              ret  16 } }
uint32_t __cdecl bsc_H140(uint32_t eaxIn, void* self) {
    lab::rec(140, self, eaxIn);
    return (lab::ret32() & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void bsc_G140() { __asm { push ecx
                                             push eax
                                             call bsc_H140
                                             add  esp, 8
                                             ret } }
void* __fastcall bsc_M2270(void* s, void*) { lab::rec(0x00422270, s); return gBsc_n; }
void* __fastcall bsc_M4330(void* s, void*, uint32_t a) { lab::rec(0x00424330, s, a); return gBsc_g; }
uint32_t __fastcall bsc_N34(void* s, void*, uint32_t a, uint32_t* out) { lab::rec(34, s, a, *out); *out = lab::ret32(); return lab::ret32(); }
} // namespace

LAB_TEST(0x004E9980, 539, CBlankScreenCamera_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004E9980;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&bsc_M2270);
    cm.mock(0x00424330, (void*)&bsc_M4330);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&bsc_M06E0);
    cm.mock(0x004C4B00, (void*)&lab::MockU32<0x004C4B00, uint32_t, uint32_t>::fn);
    cm.sites({0x004E99C0, 0x004E99E4, 0x004E9A15, 0x004E9A32, 0x004E9A64, 0x004E9AAA, 0x004E9AD7, 0x004E9B08, 0x004E9B2A, 0x004E9B70, 0x004E9B8F});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT vtN, vtG, vtO;
    vtN.set(34, (void*)&bsc_N34);
    vtG.set(140, (void*)&bsc_G140);
    vtG.set(155, (void*)&lab::MockU32<155, uint32_t>::fn);
    vtO.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) static uint8_t self[0xA0], n[0x20], g[0x40], o[0x60], data[0x10];
    gBsc_n = n; gBsc_g = g;
    static lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(n, sizeof n); sc.add(g, sizeof g); sc.add(o, sizeof o); sc.add(data, sizeof data);
    sys.declare(sc);
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, n, sizeof n); lab::fill(c.rng, g, sizeof g);
        lab::fill(c.rng, o, sizeof o); lab::fill(c.rng, data, sizeof data);
        sys.fill(c.rng);
        lab::putp(n, 0, vtN.slot); lab::putp(g, 0, vtG.slot); lab::putp(o, 0, vtO.slot);
        lab::putp(self, 0x6E, o);
        uint32_t msg = c.rng.u32();
        const uint32_t pick = c.rng.below(5);
        if (pick < 4) {
            static const uint32_t offs[] = {0x86, 0x88, 0x8A, 0x8C};
            msg = (msg & 0xFFFF0000u) | (lab::get32(self, offs[pick]) & 0xFFFFu);
        }
        void* d = (pick == 0) ? (void*)data : (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg, d); }, [&] { return h2::impl::CBlankScreenCamera_Command(self, nullptr, msg, d); });
    }
}
