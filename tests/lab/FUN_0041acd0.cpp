// Differential test: FUN_0041acd0 (0x0041ACD0) against the original code, full EAX compared on every path (the original defines only AL):
//   [this+4] == 0           -> EAX = (caller's EAX & 0xFFFFFF00) | 1       (the original is called through lab::EaxThunk with a random K, ours gets K as entryEax)
//   slot 4 of the pool [this+4] (target 0x005B04E0: __thiscall, 1 stack argument, RET 4) is a NAKED mock that, like the real target, leaves a PARTIAL EAX: AL zero / non-zero, bits 8..31
//   either the EAX it was entered with (= the vtable pointer, loaded by the original's `mov eax,[ecx]` right before the call) or random junk. The reimplementation only matches if its
//   virtual call goes through the preload thunk. On success EAX = (tbl pointer & 0xFFFFFF00) | 1 and tbl[mask & handle] = 0xFFFFFFFF (mask kept small: 0x400 byte test table).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0041acd0.cpp"

namespace {
uint32_t __cdecl H4(void* ecxIn, uint32_t eaxIn, uint32_t a1) {
    lab::rec(4u, ecxIn, a1);
    const uint32_t r = lab::ret32();
    uint32_t al = (r >> 8) & 0xFFu;
    if ((r & 3) == 0) al = 0; else if (al == 0) al = 1;
    const uint32_t upper = (r & 4) ? (eaxIn & 0xFFFFFF00u) : (lab::ret32() & 0xFFFFFF00u);
    return upper | al;
}
__declspec(naked) void MockSlot4() {          // __thiscall, 1 stack argument, RET 4; passes the entry EAX to H4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H4
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0041ACD0, 64, FUN_0041acd0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0041ACD0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(4, (void*)&MockSlot4);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t pool[0x40];
    alignas(16) uint8_t tbl[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    sc.add(tbl, sizeof tbl);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::putp(self, 4, c.rng.below(6) == 0 ? nullptr : pool);
        lab::putp(self, 0x28, tbl);
        lab::putp(pool, 0, vt.slot);
        lab::put32(pool, 0x10, c.rng.u32() & ((1u << c.rng.below(8)) - 1u));
        const uint32_t handle = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, handle); }, [&] { return h2::impl::FUN_0041acd0(self, k, handle); });
    }
}
