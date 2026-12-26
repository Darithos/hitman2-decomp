// Differential test: FUN_0040f3c0 (0x0040F3C0) against the original code. __thiscall, five stack arguments (RET 0x14; the 5th is a byte: only its low byte is tested, the upper bits are random).
// Mocks: this slots 70 / 26 / 2 / 7 / 16 (naked pass-through mocks for 16 and for the 4-arg slot 7 of the object returned by slot 26, whose results reach EAX; slot 7 of `this` pops 1 arg),
// the four CRT callees 0x005A1C68 (fopen, 2 args) / 0x005A1BBC (fseek, 3) / 0x005A1AD4 (fwrite, 4) / 0x005A1A7E (fclose, 1), all __cdecl mocks: no real file is ever opened.
// The result of p->vf7 is -1 a quarter of the time (falls through to the next path). Branches driven: a5 low byte zero / non-zero, p null / non-null, a4 zero / non-zero, fopen null / non-null, vf2 null / non-null.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040f3c0.cpp"

namespace {
alignas(16) uint8_t T0f3c0_pobj[0x20];
uint32_t T0f3c0_pass(uint32_t e) {
    switch (lab::ret32() % 4) {
        case 0: return e;
        case 1: return (e & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0xFFFFFFFFu;
        default: return lab::ret32();
    }
}
uint32_t __cdecl T0f3c0_H7p(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t d, uint32_t e) { lab::rec(0x107u, ecxIn, a, b, d, e); lab::g_env.log.push_back(eaxIn); return T0f3c0_pass(eaxIn); }
uint32_t __cdecl T0f3c0_H16(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t d) { lab::rec(16u, ecxIn, a, b, d); lab::g_env.log.push_back(eaxIn); return T0f3c0_pass(eaxIn); }
__declspec(naked) void T0f3c0_M7p() { __asm { push dword ptr [esp + 16]
                                              push dword ptr [esp + 16]
                                              push dword ptr [esp + 16]
                                              push dword ptr [esp + 16]
                                              push ecx
                                              push eax
                                              call T0f3c0_H7p
                                              add  esp, 24
                                              ret  16 } }
__declspec(naked) void T0f3c0_M16() { __asm { push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push ecx
                                             push eax
                                             call T0f3c0_H16
                                             add  esp, 20
                                             ret  12 } }
void* __fastcall T0f3c0_M26(void* self, void*, uint32_t a) { lab::rec(26u, self, a); return (lab::ret32() & 3) == 0 ? nullptr : (void*)T0f3c0_pobj; }
uint32_t __fastcall T0f3c0_M2(void* self, void*, uint32_t a) { lab::rec(2u, self, a); const uint32_t r = lab::ret32(); return (r & 3) == 0 ? 0u : (r | 1u); }
uint32_t __cdecl T0f3c0_Cfopen(uint32_t a, uint32_t b) { lab::rec(0x005A1C68u, nullptr, a, b); const uint32_t r = lab::ret32(); return (r & 3) == 0 ? 0u : (r | 1u); }
uint32_t __cdecl T0f3c0_Cfseek(uint32_t a, uint32_t b, uint32_t d) { lab::rec(0x005A1BBCu, nullptr, a, b, d); return lab::ret32(); }
uint32_t __cdecl T0f3c0_Cfwrite(uint32_t a, uint32_t b, uint32_t d, uint32_t e) { lab::rec(0x005A1AD4u, nullptr, a, b, d, e); return lab::ret32(); }
uint32_t __cdecl T0f3c0_Cfclose(uint32_t a) { lab::rec(0x005A1A7Eu, nullptr, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x0040F3C0, 203, FUN_0040f3c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040F3C0;
    lab::CallMocks cm;
    cm.mock(0x005A1C68, (void*)&T0f3c0_Cfopen);
    cm.mock(0x005A1BBC, (void*)&T0f3c0_Cfseek);
    cm.mock(0x005A1AD4, (void*)&T0f3c0_Cfwrite);
    cm.mock(0x005A1A7E, (void*)&T0f3c0_Cfclose);
    cm.sites({0x0040F415, 0x0040F427, 0x0040F435, 0x0040F43D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x20];
    static lab::MockVT svt, pvt;
    svt.set(70, (void*)&lab::MockU32<70, uint32_t>::fn);
    svt.set(26, (void*)&T0f3c0_M26);
    svt.set(2, (void*)&T0f3c0_M2);
    svt.set(7, (void*)&lab::MockU32<7, uint32_t>::fn);
    svt.set(16, (void*)&T0f3c0_M16);
    pvt.set(7, (void*)&T0f3c0_M7p);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T0f3c0_pobj, sizeof T0f3c0_pobj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T0f3c0_pobj, sizeof T0f3c0_pobj);
        lab::putp(self, 0, svt.slot);
        lab::putp(T0f3c0_pobj, 0, pvt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        const uint32_t a4 = c.rng.below(2) ? 0u : c.rng.u32() | 1u;
        const uint32_t a5 = (c.rng.below(2) ? 0u : (1u + c.rng.below(255))) | (c.rng.u32() << 8);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::FUN_0040f3c0(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
