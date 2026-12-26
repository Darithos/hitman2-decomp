// Differential test: ZItem_vf187 (0x004745D0) against the original code. Everything the function calls is mocked:
//  * this slot 183 (no args, result ignored);
//  * the global g_pSysMem (0x006A8C58) points at a mock object: slot 7 (1 stack arg, zero / non-zero result), slot 41 (1 stack arg; it WRITES the word before p, which the function re-reads), and the
//    function pointer at +8 with the range [+0xC, +0x10): the pointer is a NAKED pass-through (ECX = p, EAX = its own address at entry, RET 0) that returns its entry EAX unchanged half of the time
//    (a function that never writes EAX): only a reimplementation that preloads EAX = f matches. The range is driven around p (below / equal / above, both ends);
//  * the sub-object at this+0x78: slot 32, a NAKED pass-through with 3 stack args (RET 12) that logs ECX, entry EAX (= h) and the three arguments (h, the float bits of a2*K, 0) and returns its entry
//    EAX unchanged half of the time (the original's EAX = h at the call is the result then);
//  * p points into two blocks (the word before p is readable); p == 0 is driven too; a2 is random incl. negative / extreme / zero.
// x87: the float is computed by the same fild/fmul/fstp sequence in both; the test is run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "../../src/items/ZItem_vf187.cpp"

namespace {
alignas(16) uint8_t selfBlk[0x100], obj78[0x20], gobj[0x40], pblk[2][0x40];
uint32_t __cdecl H32(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(32u, self, eaxIn, a1, a2, a3);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock32() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H32
        add  esp, 20
        ret  12
    }
}
uint32_t __cdecl HFp(void* ecxIn, uint32_t eaxIn) {
    lab::rec(0xF0F0u, ecxIn, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MockFp() {
    __asm {
        push eax
        push ecx
        call HFp
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M41(void* self, void*, uint32_t p) {
    lab::rec(41, self, p);
    const uint32_t r = lab::ret32();
    if (p) lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), static_cast<size_t>(-4), (r & 3) == 0 ? 0u : lab::ret32());     // the word before p (may stay 0)
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004745D0, 125, ZItem_vf187) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, int32_t);
    const Fn original = (Fn)0x004745D0;
    lab::MockVT selfVt, vt78, gVt;
    selfVt.set(183, (void*)&lab::MockU32<183>::fn);
    vt78.set(32, (void*)&Mock32);
    gVt.set(7, (void*)&lab::MockZ<7, uint32_t>::fn);
    gVt.set(41, (void*)&M41);
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(obj78, sizeof obj78);
    for (auto& b : pblk) sc.add(b, sizeof b);
    sc.globalPtr(0x006A8C58, gobj, sizeof gobj);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, obj78, sizeof obj78);
        lab::fill(c.rng, gobj, sizeof gobj);
        for (auto& b : pblk) lab::fill(c.rng, b, sizeof b);
        lab::putp(selfBlk, 0, selfVt.slot);
        lab::putp(selfBlk, 0x78, obj78);
        lab::putp(obj78, 0, vt78.slot);
        lab::putp(gobj, 0, gVt.slot);
        uint8_t* const pb = pblk[c.rng.u32() & 1] + 0x10;
        const uint32_t p = (c.rng.u32() % 7 == 0) ? 0u : lab::u32Of(pb);
        // the function pointer and its range
        lab::putp(gobj, 8, (c.rng.u32() % 4 == 0) ? nullptr : (void*)&MockFp);
        const uint32_t cs = c.rng.u32() % 5, ce = c.rng.u32() % 5;
        lab::put32(gobj, 0xC, lab::u32Of(pb) + cs - 2u);
        lab::put32(gobj, 0x10, lab::u32Of(pb) + ce - 2u);
        if (c.rng.u32() % 8 == 0) lab::put32(gobj, 0xC, 0u);
        if (c.rng.u32() % 8 == 0) lab::put32(gobj, 0x10, 0xFFFFFFFFu);
        if (c.rng.u32() % 3 == 0) lab::put32(pblk[0], 0x10 - 4, 0u), lab::put32(pblk[1], 0x10 - 4, 0u);     // the word before p is zero: the vf41 path
        const int32_t a2 = (c.rng.u32() % 6 == 0) ? static_cast<int32_t>(0x80000000u) : (c.rng.u32() % 6 == 1 ? 0 : static_cast<int32_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(selfBlk, p, a2); }, [&] { return h2::impl::ZItem_vf187(selfBlk, nullptr, p, a2); });
    }
}
