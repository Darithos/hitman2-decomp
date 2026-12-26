// Differential test: FUN_00417db0 (0x00417DB0, __thiscall, no stack argument, plain RET, entryEax) against the original called through lab::EaxThunk. The list object is embedded at this+0x1D5F
// (an unaligned address inside the block; its vtable dword is stored there) with a mock vtable: slot 18 (offset 0x48, one argument = the 12-byte stack iterator, filled completely by
// the mock, R2) and slot 20 (offset 0x50, one argument: writes it[0] = 0 about a quarter of the time, else non-zero, and returns an element of a pool of four). The elements have a mock vtable with
// slot 1 (offset 4, no argument: AL = random bit, bits 8..31 random: only AL may be tested) and `this` has slot 16 (offset 0x40, one argument). The walk restarts after every hit. Stack addresses are
// never logged. Also driven: this+0x1D5F == 0 (this = 0xFFFFE2A1, the original returns before touching memory: EAX = entry EAX). EAX compared in full (0 or the entry EAX).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00417db0.cpp"

namespace {
uint8_t* sq_pool = nullptr;                                          // 4 elements of 0x20 bytes
uint32_t __fastcall sq_slot18(void* self, void*, uint32_t* it) {
    lab::rec(18u, self);
    it[0] = lab::ret32();
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    return lab::ret32();
}
void* __fastcall sq_slot20(void* self, void*, uint32_t* it) {
    const uint32_t r = lab::ret32();
    it[0] = (r & 3) == 0 ? 0u : (1u + (r >> 8));
    lab::rec(20u, self, it[0] == 0 ? 1u : 0u);
    return sq_pool + 0x20 * ((r >> 4) & 3);
}
} // namespace

LAB_TEST(0x00417DB0, 104, FUN_00417db0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00417DB0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x2000];
    alignas(16) uint8_t pool[0x80];
    sq_pool = pool;
    lab::MockVT svt, lvt, evt;
    svt.set(16, (void*)&lab::MockU32<16, void*>::fn);
    lvt.set(18, (void*)&sq_slot18);
    lvt.set(20, (void*)&sq_slot20);
    evt.set(1, (void*)&lab::MockBool<1>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::putp(self, 0, svt.slot);
        lab::putp(self, 0x1D5F, lvt.slot);
        for (uint32_t e = 0; e < 4; ++e) lab::putp(pool, e * 0x20, evt.slot);
        const uint32_t k = c.rng.u32();
        th.set(k);
        void* const obj = (i % 16 == 0) ? (void*)(uintptr_t)0xFFFFE2A1u : (void*)self;       // list pointer 0: the original returns at once
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj); }, [&] { return h2::impl::FUN_00417db0(obj, k); });
    }
}
