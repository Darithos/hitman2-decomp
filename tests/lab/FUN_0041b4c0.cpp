// Differential test: FUN_0041B4C0 (0x0041B4C0) against the original code. __thiscall, two stack arguments (RET 8: payload pointers a1, a2); EAX = the result of the last 0x0041ACA0 call.
// Fixtures: the global pointer 0x006A8C58 -> manager object G (vtable slots 7 / 41, +8 function pointer, +0xC / +0x10 bounds); a second manager object G2 that the mocks switch the global to
// on a scripted bit (so a missing re-read of the global shows up in the call log: every mock logs its receiver); `this` with +4 -> object holding the mask (+0x10) and +0x28 -> the table.
// Mocks: slot 7 (1 arg, random result, zero about half of the time), slot 41 (1 arg, writes the block header [p-4]), the computed `call eax` target (NAKED pass-through: sometimes returns its
// ENTRY EAX = the function address, so the test fails without the reimplementation's preload thunk), 0x0041ACA0 (thiscall RET 4 at both sites, logs ecx and the argument, random full EAX).
// NOT driven: a1 == 0 / a2 == 0 (the original faults on [p-4] right after; cov_waiver +0x14..+0x16 and +0x6C..+0x6E).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041b4c0.cpp"

namespace {
alignas(16) uint8_t Tb_self[0x40], Tb_sub[0x20], Tb_tab[0x400], Tb_g[0x40], Tb_g2[0x40], Tb_blk[0x100];
lab::MockVT Tb_vt;
void Tb_swap() {                                                  // the global moves to the other manager object
    uint32_t* const gp = reinterpret_cast<uint32_t*>(0x006A8C58);
    *gp = (*gp == (uint32_t)(uintptr_t)Tb_g) ? (uint32_t)(uintptr_t)Tb_g2 : (uint32_t)(uintptr_t)Tb_g;
}
uint32_t __fastcall Tb_V7(void* self, void*, uint32_t p) {
    lab::rec(7u, self, p);
    const uint32_t r = lab::ret32();
    if (r & 0x10) Tb_swap();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall Tb_V41(void* self, void*, uint32_t p) {
    lab::rec(41u, self, p);
    const uint32_t r = lab::ret32();
    *reinterpret_cast<uint32_t*>(p - 4) = lab::ret32();             // the block header
    if (r & 0x10) Tb_swap();
    return r;
}
uint32_t __cdecl Tb_Hfn(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x7B00u, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 0x10) Tb_swap();
    if (r & 1) return eaxIn;                                        // returns without writing EAX: the entry EAX
    return lab::ret32();
}
__declspec(naked) void Tb_Mfn() {                                   // thiscall target without stack args: EAX / ECX at entry go to Tb_Hfn
    __asm {
        push eax
        push ecx
        call Tb_Hfn
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0041B4C0, 231, FUN_0041b4c0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0041B4C0;
    lab::CallMocks cm;
    cm.mock(0x0041ACA0, (void*)&lab::MockU32<0x0041ACA0, uint32_t>::fn);
    cm.sites({0x0041B593, 0x0041B59B});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tb_vt.set(7, (void*)&Tb_V7);
    Tb_vt.set(41, (void*)&Tb_V41);
    lab::Scene sc;
    sc.add(Tb_self, sizeof Tb_self);
    sc.add(Tb_sub, sizeof Tb_sub);
    sc.add(Tb_tab, sizeof Tb_tab);
    sc.add(Tb_g2, sizeof Tb_g2);
    sc.add(Tb_blk, sizeof Tb_blk);
    sc.globalPtr(0x006A8C58, Tb_g, sizeof Tb_g);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, Tb_self, sizeof Tb_self);
        lab::fill(c.rng, Tb_sub, sizeof Tb_sub);
        lab::fill(c.rng, Tb_tab, sizeof Tb_tab);
        lab::fill(c.rng, Tb_g, sizeof Tb_g);
        lab::fill(c.rng, Tb_g2, sizeof Tb_g2);
        lab::fill(c.rng, Tb_blk, sizeof Tb_blk);
        sc.globalPtr(0x006A8C58, Tb_g, 0);
        lab::putp(Tb_self, 4, Tb_sub);
        lab::putp(Tb_self, 0x28, Tb_tab);
        lab::put32(Tb_sub, 0x10, (1u << c.rng.below(7)) - 1u);      // mask 0 .. 0x3F (the table has 256 dwords)
        uint8_t* const a1 = Tb_blk + 0x10 + 4 * c.rng.below(4);
        uint8_t* const a2 = c.rng.below(20) == 0 ? a1 : Tb_blk + 0x50 + 4 * c.rng.below(8);
        for (uint8_t* g : {Tb_g, Tb_g2}) {
            lab::putp(g, 0, Tb_vt.slot);
            lab::put32(g, 8, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)&Tb_Mfn);
            // bounds [lo, hi): around a1 / a2 so that each boundary of both unsigned compares is driven
            const uint32_t ref = (uint32_t)(uintptr_t)(c.rng.below(2) ? a1 : a2);
            const uint32_t pl = c.rng.below(6), ph = c.rng.below(6);
            lab::put32(g, 0xC, pl == 0 ? ref : pl == 1 ? ref + 1 : pl == 2 ? ref - 1 : pl == 3 ? ref - 0x40 : 0u);
            lab::put32(g, 0x10, ph == 0 ? ref : ph == 1 ? ref + 1 : ph == 2 ? ref - 1 : ph == 3 ? ref + 0x40 : 0xFFFFFFFFu);
        }
        if (c.rng.below(4) == 0) { lab::put32(Tb_g, 0xC, (uint32_t)(uintptr_t)Tb_blk); lab::put32(Tb_g, 0x10, (uint32_t)(uintptr_t)Tb_blk + sizeof Tb_blk); lab::put32(Tb_g2, 0xC, (uint32_t)(uintptr_t)Tb_blk); lab::put32(Tb_g2, 0x10, (uint32_t)(uintptr_t)Tb_blk + sizeof Tb_blk); }
        if (c.rng.below(5) == 0) { lab::put32(a1 - 4, 0, 0); }                                       // [p-4] == 0 -> slot 41 is called
        if (c.rng.below(5) == 0) { lab::put32(a2 - 4, 0, 0); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tb_self, a1, a2); }, [&] { return h2::impl::FUN_0041b4c0(Tb_self, nullptr, a1, a2); });
    }
}
