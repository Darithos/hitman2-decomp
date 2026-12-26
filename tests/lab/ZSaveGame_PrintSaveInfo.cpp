// Differential test: ZSaveGame_PrintSaveInfo (0x0042B220) against the original code, with a mock vtable for the collection at this->0x20.
// EAX at the RET (compared in full): the CALLER's EAX when this->0x20 is null on entry (the original is called through lab::EaxThunk with a random K, the reimplementation
// gets the same K as entryEax); 0 when this->0x20 has become null by the time the drain loop ends (slot 5 clears it on its last call in some cases); else the result of vf0(1),
// a naked pass-through mock that sometimes returns WITHOUT writing EAX (then EAX must still be the 0 the original has at the call).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/game/ZSaveGame_PrintSaveInfo.cpp"

namespace {
uint8_t (*g_el)[0x10] = nullptr;                                   // element nodes handed out by slot 21
uint8_t* g_obj = nullptr;                                          // the ZSaveGame mock object (slot 5 may clear its +0x20 on the call that ends the loop)
bool g_clearAtEnd = false;
uint32_t g_more = 0, g_moreLimit = 0, g_pos = 0, g_count = 0, g_round = 0;
// slot 5: "has more" -- non-zero for a scripted number of calls; slot 18: restart the enumeration (the round number varies the element count)
uint32_t __fastcall Slot5(void* self, void*) {
    lab::rec(5, self);
    if (g_more++ < g_moreLimit) return 1u | (lab::ret32() & 0xF0);
    if (g_clearAtEnd) lab::put32(g_obj, 0x20, 0);                  // the object is gone when the original / the reimplementation re-read this->0x20 after the last "has more"
    return 0u;
}
void __fastcall Slot18(void* self, void*, uint32_t* cookie) { lab::rec(18, self); *cookie = lab::ret32(); g_pos = 0; ++g_round; }
void* __fastcall Slot21(void* self, void*, uint32_t* cookie) {
    lab::rec(21, self);
    *cookie = lab::ret32();
    const uint32_t n = (g_count + g_round) % 5;                    // 0..4 elements per round
    return (g_pos < n) ? (void*)g_el[g_pos++] : nullptr;
}
// slot 0 (the destructor, one stack argument, RET 4): like a callee that may return without writing EAX. H0 gets (ecx, eax at entry, flag).
uint32_t __cdecl H0(void* ecxv, uint32_t eaxIn, uint32_t flag) {
    lab::rec(0, ecxv, flag);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                // EAX untouched: whatever the caller had in it
    return lab::ret32();
}
__declspec(naked) void Slot0() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0042B220, 137, ZSaveGame_PrintSaveInfo) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0042B220);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&Slot0);
    vt.set(5, (void*)&Slot5);
    vt.set(8, (void*)&lab::MockVoid<8, void*>::fn);
    vt.set(18, (void*)&Slot18);
    vt.set(21, (void*)&Slot21);
    alignas(16) uint8_t self[0x40], set[0x40];
    alignas(16) uint8_t el[4][0x10];
    g_el = el;
    g_obj = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(set, sizeof set);
    sc.add(el, sizeof el);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, set, sizeof set);
        lab::fill(c.rng, el, sizeof el);
        lab::putp(self, 0x20, (c.rng.below(8) == 0) ? nullptr : set);
        lab::putp(set, 0, vt.slot);
        for (auto& e : el) {                                       // keys: mostly small signed values (ties, negatives, zero), sometimes the extremes
            const uint32_t k = c.rng.below(12);
            lab::put32(e, 4, (k == 10) ? 0x80000000u : (k == 11) ? 0x7FFFFFFFu : (uint32_t)((int32_t)k - 4));
        }
        const uint32_t limit = c.rng.below(4), count = c.rng.below(5);
        g_clearAtEnd = (c.rng.below(4) == 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        auto run = [&](auto&& f) { g_more = 0; g_moreLimit = limit; g_pos = 0; g_count = count; g_round = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self); }); }, [&] { return run([&] { return h2::impl::ZSaveGame_PrintSaveInfo(self, k); }); });
    }
}
