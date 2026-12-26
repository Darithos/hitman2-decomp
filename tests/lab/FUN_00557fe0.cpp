// Differential test: FUN_00557fe0 (0x00557FE0, __thiscall, no stack argument, plain RET) against the original code. this (0x260 bytes) holds the
// embedded objects E1 (+0xA4: slot 12 +0x30 one argument, slot 5 +0x14 none, small signed results) and E2 (+0x150: slot 12). this slots: 33 (+0x84)
// returns V, 48 (+0xC0, none) a small signed value. V: slot 185 (+0x2E4, none), slot 180 (+0x2D0, one argument), slot 181 (+0x2D4, none: W or null).
// this[0x6E] = O (slot 177 +0x2C4, none). W: slot 115 (+0x1CC, one argument, scripted AL), slot 188 (+0x2F0, none, small signed), slot 190 (+0x2F8,
// one argument). Direct mocks: 0x00556E00 (thiscall, none), 0x00557020 (thiscall RET 4), and 0x00557350 / 0x0054C9D0 (thiscall RET 8) as naked
// mocks that log ECX, their entry EAX and both arguments and return the entry EAX half of the time (checks the preload thunk). this[0x224],
// this[0x240] small signed values (both clamps and both signs driven), this[0x244] zero half of the time. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00557fe0.cpp"

namespace {
uint8_t *g_slV = nullptr, *g_slW = nullptr;
uint32_t sl_Small() { return (uint32_t)((int32_t)(lab::ret32() % 21) - 10); }
uint32_t __fastcall sl_E5(void* self, void*) { lab::rec(5, self); return sl_Small(); }
uint32_t __fastcall sl_T48(void* self, void*) { lab::rec(48, self); return sl_Small(); }
uint32_t __fastcall sl_T33(void* self, void*) { lab::rec(33, self); return (uint32_t)(uintptr_t)g_slV; }
uint32_t __fastcall sl_V181(void* self, void*) { lab::rec(181, self); return (lab::ret32() & 3) ? (uint32_t)(uintptr_t)g_slW : 0u; }
uint32_t __fastcall sl_W188(void* self, void*) { lab::rec(188, self); return sl_Small(); }
void __cdecl sl_Rec2(uint32_t tag, void* self, uint32_t eax, uint32_t a, uint32_t b) { lab::rec(tag, self, eax, a, b); }
uint32_t __cdecl sl_Choose(uint32_t eax) { const uint32_t r = lab::ret32(); return (r & 1) ? eax : r; }
__declspec(naked) uint32_t sl_M7350() {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        push 0x00557350
        call sl_Rec2
        add  esp, 20
        pop  ecx
        pop  eax
        push eax
        call sl_Choose
        add  esp, 4
        ret  8
    }
}
__declspec(naked) uint32_t sl_MC9D0() {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        push 0x0054C9D0
        call sl_Rec2
        add  esp, 20
        pop  ecx
        pop  eax
        push eax
        call sl_Choose
        add  esp, 4
        ret  8
    }
}
} // namespace

LAB_TEST(0x00557FE0, 438, FUN_00557fe0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00557FE0;
    lab::CallMocks cm;
    cm.mock(0x00556E00, (void*)&lab::MockU32<0x00556E00>::fn);
    cm.mock(0x00557350, (void*)&sl_M7350);
    cm.mock(0x00557020, (void*)&lab::MockU32<0x00557020, uint32_t>::fn);
    cm.mock(0x0054C9D0, (void*)&sl_MC9D0);
    cm.sites({0x0055801E, 0x0055804A, 0x005580AD, 0x00558185});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtT, vtE1, vtE2, vtV, vtO, vtW;
    vtT.set(33, (void*)&sl_T33);
    vtT.set(48, (void*)&sl_T48);
    vtE1.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    vtE1.set(5, (void*)&sl_E5);
    vtE2.set(12, (void*)&lab::MockU32<1012, uint32_t>::fn);
    vtV.set(185, (void*)&lab::MockU32<185>::fn);
    vtV.set(180, (void*)&lab::MockU32<180, uint32_t>::fn);
    vtV.set(181, (void*)&sl_V181);
    vtO.set(177, (void*)&lab::MockU32<177>::fn);
    vtW.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtW.set(188, (void*)&sl_W188);
    vtW.set(190, (void*)&lab::MockU32<190, uint32_t>::fn);
    alignas(16) uint8_t self[0x260], V[0x10], O[0x10], W[0x10];
    g_slV = V; g_slW = W;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(V, sizeof V);
    sc.add(O, sizeof O);
    sc.add(W, sizeof W);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, V, sizeof V);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, W, sizeof W);
        lab::putp(self, 0, vtT.slot);
        lab::putp(self, 0xA4, vtE1.slot);
        lab::putp(self, 0x150, vtE2.slot);
        lab::putp(self, 0x6E, O);
        lab::putp(V, 0, vtV.slot);
        lab::putp(O, 0, vtO.slot);
        lab::putp(W, 0, vtW.slot);
        const uint32_t r = c.rng.u32();
        lab::put32(self, 0x224, (r & 3) == 0 ? (uint32_t)(-(int32_t)(c.rng.u32() % 3)) : 1 + c.rng.u32() % 12);
        lab::put32(self, 0x240, (uint32_t)((int32_t)(c.rng.u32() % 31) - 10));
        if ((r >> 2) & 1) lab::put32(self, 0x244, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00557fe0(self, nullptr); });
    }
}
