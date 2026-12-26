// Differential test: FUN_005b5e50 (0x005B5E50) against the original code. __thiscall, no stack args (plain RET).
// this (0x80 bytes, unaligned fields): [+0xD] name buffer (0 or not), [+9] mode (0..5: 1 and 4 write the end records), [+0x11] handle, [+0x15] stream = a mock stream block or
// the default stream global 0x006B6BB0 (declared, its vtable dword pointed at the same mock vtable), [+0x4E] / [+0x5A] table pointers (0 or not), [+0x6A] an object or null.
// Stream mock vtable: slot 6 (3 args; logs ECX, entry EAX, the args and, for the 4-byte writes, the dword behind the stack pointer instead of the pointer), slot 1 (1 arg).
// Object at +0x6A: slot 0 (1 arg). 0x005B46F0 (__thiscall, RET 0) mocked, logs ECX. Allocator: global 0x006A8C58 (through the .rdata dword 0x006643CC) = a mock (slot 3, 1 arg)
// or null (then the CRT free 0x005A0D12, cdecl 1 arg, ignores ECX, is mocked). Every mock logs its entry EAX; free mocks return their entry EAX / AL only / a new value.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b5e50.cpp"

namespace {
alignas(16) uint8_t TB5E50_self[0x80], TB5E50_st[0x20], TB5E50_obj[0x20], TB5E50_alloc[0x10];
uint32_t __cdecl TB5E50_H(uint32_t id, uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t d) {
    if (id == 6u && b == 4u) a = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a));
    if (id == 0x005A0D12u) { ecxIn = nullptr; b = 0; d = 0; }       // the CRT free ignores ECX and pops nothing (cdecl, 1 arg)
    if (id == 0x005B46F0u) { a = 0; b = 0; d = 0; eaxIn = 0; }      // no stack args; it writes EAX first (`mov eax,0x1000C ; call __chkstk`), its entry EAX is not an input
    if (id != 6u) { b = 0; d = 0; }
    lab::rec(id, ecxIn, a, b, d, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
#define TB5E50_M(NAME, ID, NARG)                                                                                                                       \
    __declspec(naked) void NAME() {                                                                                                                    \
        __asm { push dword ptr [esp + 12] } __asm { push dword ptr [esp + 12] } __asm { push dword ptr [esp + 12] } __asm { push ecx } __asm { push eax } \
        __asm { push ID } __asm { call TB5E50_H } __asm { add esp, 24 } __asm { ret NARG * 4 } }
TB5E50_M(TB5E50_S6, 6, 3)
TB5E50_M(TB5E50_S1, 1, 1)
TB5E50_M(TB5E50_O0, 0x10, 1)
TB5E50_M(TB5E50_A3, 0xA3, 1)
TB5E50_M(TB5E50_46F0, 0x005B46F0, 0)
TB5E50_M(TB5E50_Free, 0x005A0D12, 0)
} // namespace

LAB_TEST(0x005B5E50, 340, FUN_005b5e50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B5E50;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&TB5E50_Free);
    cm.mock(0x005B46F0, (void*)&TB5E50_46F0);
    cm.sites({0x005B5E6F, 0x005B5EE9, 0x005B5F15, 0x005B5F3D, 0x005B5F91});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT svt, ovt, avt;
    svt.set(6, (void*)&TB5E50_S6);
    svt.set(1, (void*)&TB5E50_S1);
    ovt.set(0, (void*)&TB5E50_O0);
    avt.set(3, (void*)&TB5E50_A3);
    lab::Scene sc;
    sc.add(TB5E50_self, sizeof TB5E50_self);
    sc.add(TB5E50_st, sizeof TB5E50_st);
    sc.add(TB5E50_obj, sizeof TB5E50_obj);
    sc.add(TB5E50_alloc, sizeof TB5E50_alloc);
    sc.globalPtr(0x006A8C58, TB5E50_alloc, 0);
    sc.global(0x006B6BB0, 0x10);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, TB5E50_self, sizeof TB5E50_self);
        lab::fill(c.rng, TB5E50_st, sizeof TB5E50_st);
        lab::fill(c.rng, TB5E50_obj, sizeof TB5E50_obj);
        lab::fill(c.rng, TB5E50_alloc, sizeof TB5E50_alloc);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006B6BB0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(svt.slot)));
        lab::putp(TB5E50_st, 0, svt.slot);
        lab::putp(TB5E50_obj, 0, ovt.slot);
        lab::putp(TB5E50_alloc, 0, avt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0); else sc.globalPtr(0x006A8C58, TB5E50_alloc, 0);
        if (c.rng.below(8) == 0) lab::put32(TB5E50_self, 0xd, 0);
        lab::put32(TB5E50_self, 9, c.rng.below(4) == 0 ? c.rng.u32() : c.rng.below(6));
        lab::putp(TB5E50_self, 0x15, c.rng.below(3) == 0 ? (void*)0x006B6BB0 : (void*)TB5E50_st);
        if (c.rng.below(3) == 0) lab::put32(TB5E50_self, 0x4e, 0);
        if (c.rng.below(3) == 0) lab::put32(TB5E50_self, 0x5a, 0);
        lab::putp(TB5E50_self, 0x6a, c.rng.below(3) == 0 ? nullptr : TB5E50_obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(TB5E50_self); }, [&] { return h2::impl::FUN_005b5e50(TB5E50_self, nullptr); });
    }
}
