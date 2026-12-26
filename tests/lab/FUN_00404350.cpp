// Differential test: FUN_00404350 (0x00404350, __thiscall, one stack argument `name`, RET 4; 136 bytes) against the original.
// this+0x84 = the list member L with a MockVT: slot 18 ([+0x48], begin: 1 arg), slot 21 ([+0x54], next: 1 arg, returns an entry or 0), slot 17 ([+0x44], remove: 1 arg).
// The iterator argument is the address of a 12-byte frame local: the mocks log it RELATIVE to the address seen by slot 18 (same local for all three calls) plus its
// 12 bytes, and slot 18 / 21 write scripted bytes into it. Slot 21 returns one of 4 entry blocks or 0 (1 in 4: the loop ends).
// Direct calls mocked: 0x005B3060 (thiscall getter, logs ECX), 0x00619070 (cdecl 2 args: returns 0 half of the time = match), 0x00403D70 (thiscall plain RET,
// logs ECX), 0x004029D0 (cdecl 1 arg). Entry+0xAF (unaligned dword) drawn 0 a third of the time.
// The `this+0x84 == 0` path (this = 0xFFFFFF7C, no memory access on it) is driven too: EAX = the caller's EAX there (EaxThunk, entryEax).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00404350.cpp"

namespace {
uintptr_t vcw4350_base;
uint8_t* vcw4350_items[4];
void vcw4350_logIt(uint32_t slot, void* self, uint32_t* it) {
    lab::rec(slot, self, (uint32_t)((uintptr_t)it - vcw4350_base), it[0], it[1], it[2]);
}
uint32_t __fastcall vcw4350_S18(void* self, void*, uint32_t* it) {
    vcw4350_base = (uintptr_t)it;
    lab::rec(18, self, 0u);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall vcw4350_S21(void* self, void*, uint32_t* it) {
    vcw4350_logIt(21, self, it);
    it[1] = lab::ret32();
    const uint32_t k = lab::ret32();
    if (k % 4 == 0) return 0u;
    return (uint32_t)(uintptr_t)vcw4350_items[(k >> 4) % 4];
}
uint32_t __fastcall vcw4350_S17(void* self, void*, uint32_t* it) {
    vcw4350_logIt(17, self, it);
    it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall vcw4350_M3060(void* ecx, void*) { lab::rec(0x005B3060, ecx); return lab::ret32(); }
uint32_t __cdecl vcw4350_M9070(uint32_t a, uint32_t b) { lab::rec(0x00619070, nullptr, a, b); return (lab::ret32() & 1) ? 0u : lab::ret32(); }
uint32_t __fastcall vcw4350_M3D70(void* ecx, void*) { lab::rec(0x00403D70, ecx); return lab::ret32(); }
uint32_t __cdecl vcw4350_M29D0(uint32_t a) { lab::rec(0x004029D0, nullptr, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x00404350, 136, FUN_00404350) {
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&vcw4350_M3060);
    cm.mock(0x00619070, (void*)&vcw4350_M9070);
    cm.mock(0x00403D70, (void*)&vcw4350_M3D70);
    cm.mock(0x004029D0, (void*)&vcw4350_M29D0);
    cm.sites({0x00404385, 0x0040438B, 0x00404399, 0x004043B5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::EaxThunk th(0x00404350);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x90], items[4][0xC0];
    lab::MockVT vt;
    vt.set(18, (void*)&vcw4350_S18);
    vt.set(21, (void*)&vcw4350_S21);
    vt.set(17, (void*)&vcw4350_S17);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 4; ++k) { sc.add(items[k], sizeof items[k]); vcw4350_items[k] = items[k]; }
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, items[k], sizeof items[k]);
            if (c.rng.below(3) == 0) lab::put32(items[k], 0xAF, 0u);
        }
        lab::putp(self, 0x84, vt.slot);
        const uint32_t name = c.rng.u32();
        const uint32_t k = c.rng.u32();
        void* s = (c.rng.below(50) == 0) ? (void*)(uintptr_t)0xFFFFFF7Cu : (void*)self;
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s, name); },
                  [&] { return h2::impl::FUN_00404350(s, k, name); });
    }
}
