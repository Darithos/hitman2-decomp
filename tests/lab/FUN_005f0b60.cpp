// Differential test: FUN_005f0b60 (0x005F0B60, __thiscall, 1 stack argument, RET 4) against the original (called through lab::EaxThunk: the null-list path
// returns the caller's EAX). The .rdata function pointer 0x00664450 (ZEngineDataBase::SRefToPtr, thiscall RET 4) is patched for the test with a mock that logs
// ECX and the handle and returns a record block; restored afterwards. g_pSysInterface (reached through the .rdata pointer 0x006643D8) is the SysIf fixture;
// its +0x189C is a mock object with slots 21 (pops 1, scripted result) and 110 (pops 1, returns 0 or a sample block whose [8] is zero or not).
// The list argument has slots 18 and 20 (each pops 1, the 12-byte iterator pointer: a stack address, logged as its distance from slot 18's); both write the whole iterator, slot 20's first dword ends the loop
// a third of the time (no cap). this has slots 88 (pops 2) and 113 (pops 1). The out-record chain [this+0x48AB] advances by [rec+4] = 0x28.
// Paths: null list, empty list, sample null, sample [8] zero, rec[4] == 5 / not, rec[0x80] > 0 / <= 0, bit 0x40 set / clear. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f0b60.cpp"

namespace {
uint8_t* f0b60_rec = nullptr;
uint8_t* f0b60_smp = nullptr;
uint32_t __fastcall f0b60_SRef(void* self, void*, uint32_t h) {
    lab::rec(0x00664450u, self, h);
    return (uint32_t)(uintptr_t)f0b60_rec;
}
uint32_t __fastcall f0b60_S110(void* self, void*, uint32_t a) {
    lab::rec(110, self, a);
    return (lab::ret32() % 4 == 0) ? 0u : (uint32_t)(uintptr_t)f0b60_smp;
}
uint32_t* f0b60_it = nullptr;          // the iterator address of this run (a stack address: logged relative to the first one)
uint32_t __fastcall f0b60_L18(void* self, void*, uint32_t* it) {
    f0b60_it = it;
    lab::rec(18, self, 0u);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall f0b60_L20(void* self, void*, uint32_t* it) {
    lab::rec(20, self, (uint32_t)((uintptr_t)it - (uintptr_t)f0b60_it));
    it[0] = (lab::ret32() % 3 == 0) ? 0u : (lab::ret32() | 1u); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
struct f0b60_Patch {
    uintptr_t slot; uint32_t old;
    f0b60_Patch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~f0b60_Patch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005F0B60, 329, FUN_005f0b60) {
    lab::EaxThunk th(0x005F0B60);
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = th.as<Fn>();
    f0b60_Patch patch(0x00664450, (void*)&f0b60_SRef);
    alignas(16) static uint8_t self[0x48C0];
    alignas(16) static uint8_t outs[0x800];
    alignas(16) static uint8_t rec[0x100];
    alignas(16) static uint8_t smp[0x40];
    alignas(16) static uint8_t snd[0x40];
    alignas(16) static uint8_t list[0x40];
    f0b60_rec = rec;
    f0b60_smp = smp;
    lab::MockVT svt, sndvt, lvt;
    svt.set(88, (void*)&lab::MockU32<88, uint32_t, uint32_t>::fn);
    svt.set(113, (void*)&lab::MockU32<113, uint32_t>::fn);
    sndvt.set(21, (void*)&lab::MockU32<21, uint32_t>::fn);
    sndvt.set(110, (void*)&f0b60_S110);
    lvt.set(18, (void*)&f0b60_L18);
    lvt.set(20, (void*)&f0b60_L20);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outs, sizeof outs);
    sc.add(rec, sizeof rec);
    sc.add(smp, sizeof smp);
    sc.add(snd, sizeof snd);
    sc.add(list, sizeof list);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outs, sizeof outs);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, smp, sizeof smp);
        lab::fill(c.rng, snd, sizeof snd);
        lab::fill(c.rng, list, sizeof list);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(snd, 0, sndvt.slot);
        lab::putp(list, 0, lvt.slot);
        lab::putp(sys.blk, 0x189C, snd);
        lab::putp(self, 0x48AB, outs);
        for (uint32_t k = 0; k + 0x28 <= sizeof outs; k += 0x28) lab::put32(outs, k + 4, 0x28);
        if (c.rng.below(3) == 0) lab::put32(smp, 8, 0);
        if (c.rng.below(2) == 0) lab::put32(rec, 4, 5);
        switch (c.rng.below(4)) {
            case 0: lab::put32(rec, 0x80, 0); break;
            case 1: lab::put32(rec, 0x80, 1); break;
            default: break;
        }
        const bool nul = c.rng.below(8) == 0;
        void* arg = nul ? nullptr : (void*)list;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005f0b60(self, k, arg); });
    }
}
