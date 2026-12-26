// Differential test: FUN_0040AE30 (0x0040AE30) against the original code. __thiscall, two stack arguments (RET 8: a1 = key dword, a2 = pointer to the settings record); EAX = this. The constructor's stores (vtable, cleared lists
// and flags, the odd-offset dwords +0x2D .. +0x3D, byte flags +0x42 / +0x4D, dword +0x45) are compared in the post-state. Mocks at all five direct call sites: 0x0040B360 (0x0040AE7A, thiscall, 1 arg, RET 4), 0x0040B2A0
// (0x0040AEE9 / 0x0040AEFA, thiscall, 2 args, RET 8) and 0x0040B7C0 (0x0040AF0B / 0x0040AF1C, thiscall, 2 args, RET 8), logging ecx and the args. The record's fields +0 / +8 / +0xC / +0x10 / +0x14 are zero or not at random
// (the all-zero case of +8 .. +0x14 takes the early return), flag byte +0x18 random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040ae30.cpp"

namespace {
alignas(16) uint8_t Tcn_self[0x60], Tcn_rec[0x20];
uint32_t __fastcall Tcn_M40b360(void* self, void*, uint32_t a) { lab::rec(0x0040B360u, self, a); return lab::ret32(); }
uint32_t __fastcall Tcn_M40b2a0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x0040B2A0u, self, a, b); return lab::ret32(); }
uint32_t __fastcall Tcn_M40b7c0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x0040B7C0u, self, a, b); return lab::ret32(); }
} // namespace

LAB_TEST(0x0040AE30, 248, FUN_0040ae30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const void*);
    const Fn original = (Fn)0x0040AE30;
    lab::CallMocks cm;
    cm.mock(0x0040B360, (void*)&Tcn_M40b360);
    cm.mock(0x0040B2A0, (void*)&Tcn_M40b2a0);
    cm.mock(0x0040B7C0, (void*)&Tcn_M40b7c0);
    cm.sites({0x0040AE7A, 0x0040AEE9, 0x0040AEFA, 0x0040AF0B, 0x0040AF1C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(Tcn_self, sizeof Tcn_self);
    sc.add(Tcn_rec, sizeof Tcn_rec);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, Tcn_self, sizeof Tcn_self);
        lab::fill(c.rng, Tcn_rec, sizeof Tcn_rec);
        const bool allZero = c.rng.below(4) == 0;
        for (uint32_t off : {0x00u, 0x08u, 0x0Cu, 0x10u, 0x14u}) if (c.rng.below(3) == 0 || (allZero && off != 0)) lab::put32(Tcn_rec, off, 0);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tcn_self, a1, Tcn_rec); }, [&] { return h2::impl::FUN_0040ae30(Tcn_self, nullptr, a1, Tcn_rec); });
    }
}
