// Differential test: ZItemButton_vf087 (0x00478220) against the original code. Everything the function calls is mocked:
//  * b (a2): slot 34 (2 stack args: the ADDRESS of the global 0x006872B0, which is logged, and the out pointer) writes the dword `out` = 3 / another value / nothing. In the original `out` is the test's
//    own argument slot on the stack (the caller's 2nd argument), in the reimplementation a local: the mock writes exactly one dword and logs the entry value (= b when the callee leaves it alone);
//  * this slots 71 (3 args) and 171 (2 args), result ignored; 0x004747D0 (the base handler, __thiscall RET 8, call site 0x004782CB): logs ECX and both arguments;
//  * the global g_pSysMem (0x006A8C58) points at a mock object: slot 7 (1 arg, zero / non-zero), slot 41 (1 arg; it WRITES the word before `this`, which the function re-reads), and the function
//    pointer at +8 with the range [+0xC, +0x10): a NAKED pass-through (ECX = this, EAX = its own address at entry) that returns its entry EAX unchanged half of the time. The range is driven around
//    `this`; `this` has 0x10 readable bytes before it;
//  * id drives the three branches: low word == word[this+0x7C], == word[this+0x86], neither (the high 16 bits are random); [this+0x60] and [this+0x82] are zero / non-zero.
// EAX is 0 on every path (compared in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemButton_vf087.cpp"

namespace {
alignas(16) uint8_t selfArea[0x120], bBlk[0x20], gobj[0x40];
uint8_t* const g_self = selfArea + 0x10;
uint32_t __fastcall M34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name, *out);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: case 1: *out = 3u; break;
        case 2: *out = lab::ret32(); break;
        default: break;                                                          // callee leaves the slot alone
    }
    return lab::ret32();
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
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), static_cast<size_t>(-4), (r & 3) == 0 ? 0u : lab::ret32());     // the word before p (may stay 0)
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00478220, 215, ZItemButton_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00478220;
    lab::CallMocks cm;
    cm.mock(0x004747D0, (void*)&lab::MockU32<0x004747D0, uint32_t, uint32_t>::fn);
    cm.sites({0x004782CB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt, bVt, gVt;
    selfVt.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    selfVt.set(171, (void*)&lab::MockU32<171, uint32_t, uint32_t>::fn);
    bVt.set(34, (void*)&M34);
    gVt.set(7, (void*)&lab::MockZ<7, uint32_t>::fn);
    gVt.set(41, (void*)&M41);
    lab::Scene sc;
    sc.add(selfArea, sizeof selfArea);
    sc.add(bBlk, sizeof bBlk);
    sc.globalPtr(0x006A8C58, gobj, sizeof gobj);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, selfArea, sizeof selfArea);
        lab::fill(c.rng, bBlk, sizeof bBlk);
        lab::fill(c.rng, gobj, sizeof gobj);
        lab::putp(g_self, 0, selfVt.slot);
        lab::putp(bBlk, 0, bVt.slot);
        lab::putp(gobj, 0, gVt.slot);
        if (c.rng.u32() % 5 == 0) lab::put32(g_self, 0x60, 0u);
        if (c.rng.u32() % 4 == 0) lab::put32(g_self, 0x82, 0u);
        if (c.rng.u32() % 3 == 0) lab::put32(selfArea, 0x10 - 4, 0u);                // the word before this is zero: the vf41 path
        uint32_t id;
        switch (c.rng.u32() % 3) {
            case 0: id = (c.rng.u32() & 0xFFFF0000u) | lab::get32(g_self, 0x7C - 2) >> 16; break;   // low word == word[+0x7C] (the word at +0x7C is bytes 0x7C,0x7D)
            case 1: id = (c.rng.u32() & 0xFFFF0000u) | (lab::get32(g_self, 0x86) & 0xFFFFu); break;
            default: id = c.rng.u32(); break;
        }
        if (c.rng.u32() % 7 == 0) id = (id & 0xFFFF0000u) | (lab::get32(g_self, 0x7C) & 0xFFFFu);
        // the function pointer and its range around `this`
        lab::putp(gobj, 8, (c.rng.u32() % 4 == 0) ? nullptr : (void*)&MockFp);
        const uint32_t cs = c.rng.u32() % 5, ce = c.rng.u32() % 5;
        lab::put32(gobj, 0xC, lab::u32Of(g_self) + cs - 2u);
        lab::put32(gobj, 0x10, lab::u32Of(g_self) + ce - 2u);
        if (c.rng.u32() % 8 == 0) lab::put32(gobj, 0xC, 0u);
        if (c.rng.u32() % 8 == 0) lab::put32(gobj, 0x10, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, id, bBlk); }, [&] { return h2::impl::ZItemButton_vf087(g_self, nullptr, id, bBlk); });
    }
}
