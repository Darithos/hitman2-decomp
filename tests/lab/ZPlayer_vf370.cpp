// Differential test: ZPlayer_vf370 (0x0045EC90) against the original code. Lab v2: the direct call 0x0045D830 (__thiscall, no stack args; AL = yes/no with junk upper bits) is mocked;
// everything else is virtual:
//   on this : slot 386 (RET 4: one of three hand objects), slot 140 (5 dwords, logged raw), slot 368 (1 dword; NAKED mock that sometimes writes only AL on top of the entry EAX = the vtable pointer)
//   on a hand object : slot 9 (RET 0x14: &L0, a1..a4; NAKED mock: writes L0 (zero about a quarter of the time), returns a FLOAT in ST0 and either a scripted EAX or NO EAX change -- the
//                      original has the hand pointer in EAX at the call), slot 12 (RET 4: L0, FLOAT in ST0), slot 10 (no args; NAKED, sometimes only AL on top of the entry EAX)
// The float results are special values (NaN, signalling NaN, inf, denormals, zeros): FLD/FSTP must carry them bit-exactly into the vf140 / vf368 arguments. The memory read around the calls
// is observable: this+0x9B1 / 0x440 / the vtable pointer are rewritten by some mocks (vf140 must use the vtable read BEFORE vf12; the third slot-386 call and vf368 re-read it: the
// switched-to table has its OWN slot-386 / slot-368 mocks with other log tags, so a stale-table dispatch shows up in the call log). The local L0 whose address vf9 receives is rewritten by
// slot 386 / slot 12 after vf9 ran (the original re-reads it for the slot-12 and the slot-140 argument). The full EAX is compared on every one of the five return paths.
// Run at x87 precision control 24, 53 and 64 (FNLAB_PC).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf370.cpp"

namespace {
uint8_t* g_self = nullptr;                                                   // the block both sides work on
lab::MockVT* g_vtAlt = nullptr;                                              // an alternative vtable for `this` (vf12 may switch to it: vf140 must still use the old one)
uint32_t g_eaxIn9 = 0, g_eaxIn10 = 0, g_eaxIn368 = 0;                        // EAX at the entry of the three naked mocks
uint32_t g_f9 = 0, g_f12 = 0;                                                // float bit patterns the naked mocks load into ST0

void Disturb(uint32_t k) {                                                   // k = scripted random value: rewrite things the original reads later
    if (k & 1) lab::put32(g_self, 0x9B1, lab::ret32());
    if (k & 2) lab::put32(g_self, 0x440, lab::ret32());
}

// ---- the 0x0045D830 test --------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall M45D830(void* self, void*) {
    lab::rec(0x0045D830, self);
    const uint32_t r = lab::ret32();
    Disturb(lab::ret32());
    return (r & 0x100) ? (r & 0xFFFFFF00u) : (r | 1u);                       // AL = 0 about half of the time (then the function goes on), junk in bits 8..31 in both cases
}

// The local the original passes to slot 9 (&L0): the mocks that run AFTER slot 9 sometimes rewrite it, because the original re-reads L0 after the second slot-386 call (for the
// slot-12 argument) and again after slot 12 (for the slot-140 argument). Null until slot 9 ran (the first slot-386 call comes before it).
uint32_t* g_pL0 = nullptr;
void ScribbleL0() {
    const uint32_t w = lab::ret32();
    const uint32_t v = lab::ret32();                                         // both drawn unconditionally: the original and ours consume the same script
    if (g_pL0 && (w & 3) == 0) *g_pL0 = v;
}

// ---- this: slot 386 / 140 / 368 -------------------------------------------------------------------------------------------------------------------------
// `this` has two vtables (vtSelf, vtAlt; slot 12 may switch to vtAlt in the middle of the run). Their slots 386 and 368 are DIFFERENT functions that log a different tag
// (386 / 0x1386, 368 / 0x1368), so a version that dispatches the third slot-386 call or slot 368 through a stale (pre-switch) vtable instead of re-reading it is caught.
void* g_hand[3] = {};
void* Slot386Body(unsigned tag, void* self, uint32_t idx) {
    lab::rec(tag, self, idx);
    Disturb(lab::ret32());
    ScribbleL0();
    return g_hand[lab::ret32() % 3u];
}
void* __fastcall Slot386(void* self, void*, uint32_t idx) { return Slot386Body(386, self, idx); }
void* __fastcall Slot386Alt(void* self, void*, uint32_t idx) { return Slot386Body(0x1386, self, idx); }
uint32_t H368Body(unsigned tag, void* self, uint32_t f) {
    lab::rec(tag, self, f);
    const uint32_t k = lab::ret32();
    if (k & 1) return (g_eaxIn368 & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);   // only AL written
    return lab::ret32();
}
uint32_t __cdecl H368(void* self, uint32_t f) { return H368Body(368, self, f); }
uint32_t __cdecl H368Alt(void* self, uint32_t f) { return H368Body(0x1368, self, f); }
__declspec(naked) void Slot368() {                                           // __thiscall, 1 stack arg, RET 4
    __asm {
        mov  g_eaxIn368, eax
        push dword ptr [esp + 4]
        push ecx
        call H368
        add  esp, 8
        ret  4
    }
}
__declspec(naked) void Slot368Alt() {
    __asm {
        mov  g_eaxIn368, eax
        push dword ptr [esp + 4]
        push ecx
        call H368Alt
        add  esp, 8
        ret  4
    }
}

// ---- hand: slot 9 / 12 / 10 ---------------------------------------------------------------------------------------------------------------------------
uint32_t __cdecl H9(void* self, uint32_t* outL0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(9, self, *outL0, a1, a2, a3, a4);                               // *outL0 is the incoming value of the caller's local: must be 0
    g_pL0 = outL0;
    const uint32_t k = lab::ret32();
    *outL0 = (k & 3) == 0 ? 0u : lab::ret32() | 1u;                          // zero a quarter of the time (the early return)
    g_f9 = lab::specialF32(lab::g_env.ret);
    Disturb(lab::ret32());
    if (k & 4) return g_eaxIn9;                                              // writes no EAX: the hand pointer comes back
    return lab::ret32();
}
__declspec(naked) void Slot9() {                                             // __thiscall, 5 stack args, RET 0x14; float result in ST0
    __asm {
        mov  g_eaxIn9, eax
        push dword ptr [esp + 20]                                            // a4
        push dword ptr [esp + 20]                                            // a3
        push dword ptr [esp + 20]                                            // a2
        push dword ptr [esp + 20]                                            // a1
        push dword ptr [esp + 20]                                            // &L0
        push ecx
        call H9
        add  esp, 24
        fld  dword ptr [g_f9]
        ret  0x14
    }
}
void __cdecl H12(void* self, uint32_t l0) {
    lab::rec(12, self, l0);
    g_f12 = lab::specialF32(lab::g_env.ret);
    if (lab::ret32() & 1) lab::putp(g_self, 0, g_vtAlt->slot);               // switch the vtable of `this`: vf140 must still be taken from the OLD one
    ScribbleL0();                                                            // the slot-140 argument is the L0 re-read AFTER this call
}
__declspec(naked) void Slot12() {                                            // __thiscall, 1 stack arg, RET 4; float result in ST0
    __asm {
        push dword ptr [esp + 4]
        push ecx
        call H12
        add  esp, 8
        fld  dword ptr [g_f12]
        ret  4
    }
}
uint32_t __cdecl H10(void* self) {
    lab::rec(10, self);
    const uint32_t k = lab::ret32();
    if (k & 1) return (g_eaxIn10 & 0xFFFFFF00u) | ((k >> 8) & 0xFFu);        // only AL written on top of the entry EAX (zero about 1/256 of the time -> mostly "busy")
    return (k & 2) ? (lab::ret32() & 0xFFFFFF00u) : lab::ret32();
}
__declspec(naked) void Slot10() {                                            // __thiscall, no stack args
    __asm {
        mov  g_eaxIn10, eax
        push ecx
        call H10
        add  esp, 4
        ret
    }
}
} // namespace

LAB_TEST(0x0045EC90, 209, ZPlayer_vf370) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, void*, void*);
    const Fn original = (Fn)0x0045EC90;
    lab::MockVT vtSelf, vtAlt, vtHand;
    vtSelf.set(386, (void*)&Slot386);
    vtSelf.set(368, (void*)&Slot368);
    vtAlt.set(386, (void*)&Slot386Alt);
    vtAlt.set(368, (void*)&Slot368Alt);
    vtSelf.set(140, (void*)&lab::MockU32<140, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtAlt.set(140, (void*)&lab::MockU32<0x8C, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // a different slot tag in the log: proves which table vf140 came from
    vtHand.set(9, (void*)&Slot9);
    vtHand.set(12, (void*)&Slot12);
    vtHand.set(10, (void*)&Slot10);
    g_vtAlt = &vtAlt;
    lab::CallMocks cm;
    cm.mock(0x0045D830, (void*)&M45D830);
    cm.sites({0x0045ECA3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA00];
    alignas(16) uint8_t blk[0x280];                                          // the object at this+0x6C: two dwords at +0x5D and +0x241 are cleared
    alignas(16) uint8_t hand[3][0x20];
    g_self = self;
    for (int k = 0; k < 3; ++k) g_hand[k] = hand[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    for (auto& h : hand) sc.add(h, sizeof h);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        for (auto& h : hand) { lab::fill(c.rng, h, sizeof h); lab::putp(h, 0, vtHand.slot); }
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x6C, blk);
        lab::put32(self, 0x440, (c.rng.below(3) == 0) ? c.rng.u32() | 0x40000u : c.rng.u32() & ~0x40000u);   // bit 0x40000 set about a third of the time
        void* const a1 = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        void* const a2 = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        void* const a3 = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        void* const a4 = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { g_pL0 = nullptr; return original(self, a1, a2, a3, a4); },
                  [&] { g_pL0 = nullptr; return h2::impl::ZPlayer_vf370(self, nullptr, a1, a2, a3, a4); });
    }
}
