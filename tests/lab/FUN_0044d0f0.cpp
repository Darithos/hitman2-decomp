// Differential test: FUN_0044d0f0 (0x0044D0F0) against the original code (__thiscall, one stack argument i, RET 4): call [[sys+0x170C]+0x168]([this+0x40][i], [this+0x4C][i]) then
// [this+0x40][i] = 0, with the table pointer RE-READ after the call. EAX = the virtual call's EAX.
// The slot-90 mock is NAKED and, like a real callee, sometimes returns WITHOUT writing EAX (the entry EAX = the first argument must come back), sometimes writes only AL, sometimes all of
// EAX; it logs ECX, both arguments and the entry EAX. In some cases it also redirects [this+0x40] to another table (so a missing re-read shows up in the post-state).
// Global fixture: g_pSysInterface (0x006A8C64) -> sys block, with the helper object at sys+0x170C. The two tables may be the same table.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_0044d0f0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_alt = nullptr;
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(slot, self, a, b, eaxIn);
    if ((lab::ret32() & 3) == 0) lab::putp(g_self, 0x40, g_alt);    // the callee moves the table: the original re-reads [this+0x40] after the call
    return Leak(eaxIn);
}
__declspec(naked) void M90() {                  // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        push 90
        call H
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x0044D0F0, 56, FUN_0044d0f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044D0F0;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t tabs[3][0x80];              // tables of 32 dwords: A, B and an alternative table
    alignas(16) uint8_t helper[0x40];               // the object at sys+0x170C
    lab::MockVT hvt;
    hvt.set(90, (void*)&M90);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& t : tabs) sc.add(t, sizeof t);
    sc.add(helper, sizeof helper);
    sys.declare(sc);
    g_self = self;
    g_alt = tabs[2];
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& t : tabs) lab::fill(c.rng, t, sizeof t);
        lab::fill(c.rng, helper, sizeof helper);
        lab::putp(helper, 0, hvt.slot);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x170C, helper);
        lab::putp(self, 0x40, tabs[0]);
        lab::putp(self, 0x4C, c.rng.below(4) == 0 ? tabs[0] : tabs[1]);     // sometimes the same table
        const uint32_t idx = c.rng.below(32);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::FUN_0044d0f0(self, nullptr, idx); });
    }
}
