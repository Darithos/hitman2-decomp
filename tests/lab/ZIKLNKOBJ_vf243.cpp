// Differential test: ZIKLNKOBJ_vf243 (0x00470910) against the original code. The FULL EAX is compared, the original is called through lab::EaxThunk with a random entry EAX
// (passed to the reimplementation as `entryEax`).
//
// Objects: `self` (the ZIKLNKOBJ, container pointer at +0x1F1, 0x004724B0 receiver at +0x1F5), two container objects A and B (the mocks swap this->0x1F1 between them and rewrite
// this->0x1F5 while the function runs, so every re-read of those fields shows up in the call log: the original reads +0x1F1 four times, always after a call), eight "cells"
// (what the container's vf21 returns a pointer to: a cell holds an element pointer or 0) and four element objects with a vtable (slot 0 = the deleting destructor, one stack arg).
//   container slot 18 (0x48) / slot 21 (0x54) / slot 17 (0x44): __thiscall (iterator*), RET 4. They are handed the address of the function's stack iterator (12 bytes): the mocks log the
//        iterator CONTENTS at entry (so the state really travels between the calls on the same buffer) and write scripted words over the whole 12 bytes (R2).
//        slot 21 returns 0 or a pointer to a cell (limited to a few rounds so the loop ends).
//   element slot 0: __thiscall (flag), logs the flag.
//   0x004724B0: __thiscall (ECX = this->0x1F5), no stack args, naked EAX pass-through mock that sometimes returns WITHOUT writing EAX (like the real `cmp [ecx],0 ; jz ret`), sometimes
//        writes only AL, sometimes a full EAX. The result is only right when the entry EAX the original had at 0x00470973 is reproduced (caller's EAX with a null container pointer,
//        0 after the loop).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZIKLNKOBJ_vf243.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t g_contA[0x10], g_contB[0x10];
uint32_t g_cells[8];
int g_rounds = 0;

void Churn() {                                                // the mocks move the fields the original re-reads
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_self, 0x1F1, (r & 4) ? (void*)g_contB : (void*)g_contA);
    if ((r & 0x18) == 0) lab::put32(g_self, 0x1F5, lab::ret32());
}
void LogIt(const uint32_t* it) { for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(it[i]); }
uint32_t __fastcall M18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) it[i] = lab::ret32();
    Churn();
    return lab::ret32();
}
uint32_t __fastcall M17(void* self, void*, uint32_t* it) {
    lab::rec(17, self);
    LogIt(it);
    for (int i = 0; i < 3; ++i) it[i] = lab::ret32();
    Churn();
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, uint32_t* it) {
    lab::rec(21, self);
    LogIt(it);
    ++g_rounds;
    const uint32_t r = lab::ret32();
    for (int i = 0; i < 3; ++i) it[i] = lab::ret32();
    Churn();
    if (g_rounds > 6 || (r % 3) == 0) return 0;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_cells[lab::ret32() % 8]));
}
uint32_t __cdecl H4724B0(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x004724B0, ecxv);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M4724B0() {          // __thiscall, no stack arguments, RET 0; calls H4724B0(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H4724B0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00470910, 115, ZIKLNKOBJ_vf243) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00470910);
    const Fn original = th.as<Fn>();
    lab::MockVT vtC;                                          // the containers
    vtC.set(18, (void*)&M18);
    vtC.set(17, (void*)&M17);
    vtC.set(21, (void*)&M21);
    lab::MockVT vtE;                                          // the elements
    vtE.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x004724B0, (void*)&M4724B0);
    cm.sites({0x00470979});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t elem[4][0x10];
    g_self = self;
    lab::putp(g_contA, 0, vtC.slot);
    lab::putp(g_contB, 0, vtC.slot);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 4; ++k) { lab::fill(c.rng, elem[k], sizeof elem[k]); lab::putp(elem[k], 0, vtE.slot); }
        for (int k = 0; k < 8; ++k) g_cells[k] = c.rng.below(3) == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(elem[c.rng.below(4)]));
        const uint32_t sel = c.rng.below(8);
        if (sel == 0) lab::put32(self, 0x1F1, 0);             // no container: the caller's EAX reaches 0x004724B0
        else lab::putp(self, 0x1F1, (sel & 1) ? (void*)g_contB : (void*)g_contA);
        const uint32_t k = c.rng.u32();                       // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_rounds = 0; return original(self); },
                  [&] { g_rounds = 0; return h2::impl::ZIKLNKOBJ_vf243(self, k); });
    }
}
