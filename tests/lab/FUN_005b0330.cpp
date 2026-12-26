// Differential test: FUN_005b0330 (0x005B0330) against the original code. __thiscall, one stack argument (RET 4: the optional sink object a1); EAX = the number of unused slots. The original builds a zeroed byte
// buffer on the stack (CRT probe 0x005A1750, which runs for real on both sides; the call site is not mocked). The iterator provider [this+8] has slot 18 (+0x48, 1 arg: writes the whole 16-byte stack iterator) and
// slot 20 (+0x50, 1 arg: the next index e in 1..n and it[0] non-zero for the first T calls); a1 has slot 1 (+4, 1 arg). Slots already marked repeat harmlessly. n = 1..8, mask in {0xF, 0xFF, 0x1F, 0x3F}.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b0330.cpp"

namespace {
uint32_t Trf_calls20 = 0, Trf_T = 0, Trf_n = 1;
void __fastcall Trf_M18(void* self, void*, uint32_t it) {
    lab::rec(18u, self);
    for (int k = 0; k < 4; ++k) lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(it)), 4 * k, lab::ret32());
}
uint32_t __fastcall Trf_M20(void* self, void*, uint32_t it) {
    lab::rec(20u, self);
    const uint32_t k = Trf_calls20++;
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(it)), 0, (k < Trf_T) ? (lab::ret32() | 1u) : 0u);
    return 1 + lab::ret32() % Trf_n;
}
} // namespace

LAB_TEST(0x005B0330, 207, FUN_005b0330) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B0330;
    alignas(16) static uint8_t self[0x20], tab[0x40], prov[0x20], sink[0x20];
    static lab::MockVT pvt, svt;
    pvt.set(18, (void*)&Trf_M18);
    pvt.set(20, (void*)&Trf_M20);
    svt.set(1, (void*)&lab::MockVoid<1, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    sc.add(prov, sizeof prov);
    sc.add(sink, sizeof sink);
    static const uint32_t masks[] = {0xF, 0xFF, 0x1F, 0x3F};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        lab::fill(c.rng, prov, sizeof prov);
        lab::fill(c.rng, sink, sizeof sink);
        lab::putp(prov, 0, pvt.slot);
        lab::putp(sink, 0, svt.slot);
        Trf_n = c.rng.below(8) == 0 ? 1u : 1 + c.rng.below(8);
        lab::put32(self, 0x0C, c.rng.below(10) == 0 ? 0u : Trf_n);
        lab::putp(self, 0x04, tab);
        lab::putp(self, 0x08, c.rng.below(5) == 0 ? nullptr : (void*)prov);
        lab::put32(self, 0x10, masks[c.rng.below(4)]);
        Trf_T = c.rng.below(7);
        void* const a1 = c.rng.below(4) == 0 ? nullptr : (void*)sink;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Trf_calls20 = 0; return original(self, a1); },
                  [&] { Trf_calls20 = 0; return h2::impl::FUN_005b0330(self, nullptr, a1); });
    }
}
