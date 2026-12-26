// Differential test: CCutSequenceList_CleanUp (0x00492C50, __thiscall, no stack argument, plain RET) against the original code. g_pSysInterface fixture
// (sysif.h). Mocks: DeactivateCamera 0x00492280 (no arg), PopObject 0x004927B0 (1 arg), GeomRefToBasePtr 0x00424320 (1 arg; a block or null),
// RemoveDuplicatedObject 0x00492980 (2 args), GeomPtrToRef 0x00424310 / GeomRefToPtr 0x00424330 (1 arg; the latter returns the block Q, never null: the
// original dereferences it unchecked). The two REFTAB32 members share one mock vtable: slot 18 writes the cell, slot 20 writes the next cell (zero a third of
// the time), slot 21 is NAKED and returns zero a third of the time (both naked slots log whether their entry EAX was &cell, rule z for the loops), slot 3
// logs. The owner geom at +0x6E: slot 71 (3 args) and slot 72 (3 args; NAKED, returns its entry EAX half of the time: callee-EAX), Q: slot 127 (1 arg).
// The byte arrays at [+0xBA] / [+0xBE] hold the count [+0x118] in -1..16. EAX in full.
// List mocks write what the real REFTAB methods write (slot 18: 12 bytes head / 0 / 1, slot 20 / 21: 8; lab::refRunInit / refRunNext; refRunSeen logs
// the iterator's upper dwords), so an iterator declared too small is overrun as in the game (round r1226a, live run 2026-12-25).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CCutSequenceList_CleanUp.cpp"

namespace {
uint8_t *g_cslG, *g_cslQ;
uint32_t __fastcall cslc_T18(void* self, void*, uint32_t* cell) { lab::rec(18, self); lab::refRunInit(cell, lab::ret32() | 1u); return lab::ret32(); }
uint32_t __cdecl cslc_T20H(uint32_t eaxIn, void* self, uint32_t* cell) {
    lab::rec(20, self, (uint32_t)(eaxIn == (uint32_t)(uintptr_t)cell));
    lab::refRunSeen(cell);
    lab::refRunNext(cell, (lab::ret32() % 3 == 0) ? 0u : (lab::ret32() | 1u), lab::get32(cell, 4) + 1u);
    return (lab::ret32() & 1) ? 0x7E11u : lab::ret32();
}
__declspec(naked) void cslc_T20() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call cslc_T20H
                                            add  esp, 12
                                            ret  4 } }
uint32_t __cdecl cslc_T21H(uint32_t eaxIn, void* self, uint32_t* cell) {
    lab::rec(21, self, (uint32_t)(eaxIn == (uint32_t)(uintptr_t)cell));
    lab::refRunSeen(cell);
    lab::refRunNext(cell, lab::ret32(), lab::get32(cell, 4) + 1u);
    return (lab::ret32() % 3 == 0) ? 0u : (lab::ret32() | 1u);
}
__declspec(naked) void cslc_T21() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call cslc_T21H
                                            add  esp, 12
                                            ret  4 } }
uint32_t __cdecl cslc_G72H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(72, self, a, b, c, eaxIn);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void cslc_G72() { __asm { push dword ptr [esp + 12]
                                            push dword ptr [esp + 12]
                                            push dword ptr [esp + 12]
                                            push ecx
                                            push eax
                                            call cslc_G72H
                                            add  esp, 20
                                            ret  12 } }
void* __fastcall cslc_M4320(void* self, void*, uint32_t ref) { lab::rec(0x00424320, self, ref); return (lab::ret32() % 3 == 0) ? nullptr : g_cslG; }
void* __fastcall cslc_M4330(void* self, void*, uint32_t ref) { lab::rec(0x00424330, self, ref); return g_cslQ; }
} // namespace

LAB_TEST(0x00492C50, 416, CCutSequenceList_CleanUp) {
    lab::FrameWatch(true);
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00492C50;
    lab::CallMocks cm;
    cm.mock(0x00492280, (void*)&lab::MockU32<0x00492280>::fn);
    cm.mock(0x004927B0, (void*)&lab::MockU32<0x004927B0, uint32_t>::fn);
    cm.mock(0x00424320, (void*)&cslc_M4320);
    cm.mock(0x00492980, (void*)&lab::MockU32<0x00492980, uint32_t, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&cslc_M4330);
    cm.sites({0x00492C5D, 0x00492C93, 0x00492CED, 0x00492CFB, 0x00492D6C, 0x00492DB3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtT, vtO, vtQ;
    vtT.set(3, (void*)&lab::MockU32<3>::fn);
    vtT.set(18, (void*)&cslc_T18);
    vtT.set(20, (void*)&cslc_T20);
    vtT.set(21, (void*)&cslc_T21);
    vtO.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    vtO.set(72, (void*)&cslc_G72);
    vtQ.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t O[0x40], Q[0x60], G[0x20], A1[0x20], A2[0x20];
    g_cslG = G; g_cslQ = Q;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(O, sizeof O);
    sc.add(Q, sizeof Q);
    sc.add(G, sizeof G);
    sc.add(A1, sizeof A1);
    sc.add(A2, sizeof A2);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, Q, sizeof Q);
        lab::fill(c.rng, G, sizeof G);
        lab::fill(c.rng, A1, sizeof A1);
        lab::fill(c.rng, A2, sizeof A2);
        sys.fill(c.rng);
        lab::putp(self, 0x138, vtT.slot);
        lab::putp(self, 0x11C, vtT.slot);
        lab::putp(self, 0x6E, O);
        lab::putp(O, 0, vtO.slot);
        lab::putp(Q, 0, vtQ.slot);
        lab::putp(self, 0xBA, A1);
        lab::putp(self, 0xBE, A2);
        lab::put32(self, 0x118, (uint32_t)((int32_t)c.rng.below(18) - 1));
        if (c.rng.u32() & 1) lab::put32(self, 0xB2, 0u);
        if (c.rng.u32() & 1) self[0xC4] = 0;
        if (c.rng.u32() & 1) self[0xCA] = 0;
        if (c.rng.u32() & 1) lab::put32(Q, 0x4C, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CCutSequenceList_CleanUp(self, nullptr); });
    }
}
