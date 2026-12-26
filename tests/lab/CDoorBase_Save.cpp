// Differential test: CDoorBase_Save (0x004CE0F0, __thiscall(stream), RET 4) against the original code. Direct mocks (thiscall RET 4, log ECX = the stream and the dword):
// 0x0042BE00 (7 sites), 0x0042BF00 (1 site), 0x0042BDC0 (18 sites). Virtual mocks: this->vf2 (returns the owner block), owner->vf58 (1 arg: returns r or 0), r->vf34 (4 args:
// 0 or not, scripted per call), list [+0x67] vf5 / vf18 / vf20 (the iterator is written by the mocks, 0 ends the loop: rule (z)), the embedded list this+0x6B vf5 / vf18 /
// vf21 (returns one of 4 entry blocks or 0), entry objects vf1 (1 arg = stream). Iterator pointers are not logged (the original's frame slot and our local differ in address);
// vf20 / vf21 log the iterator's value (written by the mocks before). The null handler g_pInt3Handler (0x006A8C88, declared) is a `void __cdecl()` mock or 0 (INT3: a vectored
// handler logs it and continues after the breakpoint, on both sides). Cases: [+0x263] 0 / not, [+0x2D] forced by the vf34 results, list [+0x67] null / set (and cleared by
// the first 0x0042BDC0 after it, to reach the re-check), lists empty / several elements. EAX compared in full. Standard iteration count (4000).
// List mocks write what the real REFTAB methods write (slot 18: 12 bytes head / 0 / 1, slot 20 / 21: 8; lab::refRunInit / refRunNext; refRunSeen logs
// the iterator's upper dwords), so an iterator declared too small is overrun as in the game (round r1226a, live run 2026-12-25).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CDoorBase_Save.cpp"

namespace {
alignas(16) uint8_t g_ulce0f0_owner[0x10], g_ulce0f0_r[0x10], g_ulce0f0_list[0x10], g_ulce0f0_ent[4][0x10], g_ulce0f0_obj[0x10];
uint8_t* g_ulce0f0_self = nullptr;
int g_ulce0f0_clearAt = -1, g_ulce0f0_nDword = 0;
volatile bool g_ulce0f0_armed = false;

uint32_t __fastcall ulce0f0_MBE00(void* ecx, void*, uint32_t a) { lab::rec(0x0042BE00, ecx, a); return lab::ret32(); }
uint32_t __fastcall ulce0f0_MBF00(void* ecx, void*, uint32_t a) { lab::rec(0x0042BF00, ecx, a); return lab::ret32(); }
uint32_t __fastcall ulce0f0_MBDC0(void* ecx, void*, uint32_t a) {
    lab::rec(0x0042BDC0, ecx, a);
    if (g_ulce0f0_nDword++ == g_ulce0f0_clearAt) lab::put32(g_ulce0f0_self, 0x67, 0u);   // the list pointer vanishes (re-read at 0x004CE27C)
    return lab::ret32();
}
void* __fastcall ulce0f0_V2(void* ecx, void*) { lab::rec(2, ecx); return g_ulce0f0_owner; }
void* __fastcall ulce0f0_V58(void* ecx, void*, uint32_t a) { lab::rec(58, ecx, a); return (lab::ret32() % 4 == 0) ? nullptr : g_ulce0f0_r; }
uint32_t __fastcall ulce0f0_V34(void* ecx, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(34, ecx, a, b, c, d);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : r;
}
uint32_t __fastcall ulce0f0_L5(void* ecx, void*) { lab::rec(0x105, ecx); return lab::ret32(); }
uint32_t __fastcall ulce0f0_L18(void* ecx, void*, uint32_t* it) { lab::rec(0x118, ecx); lab::refRunInit(it, lab::ret32()); return lab::ret32(); }
uint32_t __fastcall ulce0f0_L20(void* ecx, void*, uint32_t* it) {
    lab::rec(0x120, ecx, *it);
    lab::refRunSeen(it);
    const uint32_t r = lab::ret32();
    lab::refRunNext(it, (r % 3 == 0) ? 0u : (r | 1u), lab::get32(it, 4) + 1u);
    return lab::ret32();
}
uint32_t __fastcall ulce0f0_E5(void* ecx, void*) { lab::rec(0x205, ecx); return lab::ret32(); }
uint32_t __fastcall ulce0f0_E18(void* ecx, void*, uint32_t* it) { lab::rec(0x218, ecx); lab::refRunInit(it, lab::ret32()); return lab::ret32(); }
void* __fastcall ulce0f0_E21(void* ecx, void*, uint32_t* it) {
    lab::rec(0x221, ecx, *it);
    lab::refRunSeen(it);
    lab::refRunNext(it, lab::ret32(), lab::get32(it, 4) + 1u);
    return (lab::ret32() % 3 == 0) ? nullptr : g_ulce0f0_ent[lab::ret32() % 4];
}
uint32_t __fastcall ulce0f0_O1(void* ecx, void*, uint32_t s) { lab::rec(0x301, ecx, s); return lab::ret32(); }
void __cdecl ulce0f0_Handler() { lab::rec(0x006A8C88u, nullptr); }
LONG CALLBACK ulce0f0_Veh(EXCEPTION_POINTERS* e) {
    if (!g_ulce0f0_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);
    e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x004CE0F0, 576, CDoorBase_Save) {
    lab::FrameWatch(true);
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&ulce0f0_MBE00);
    cm.mock(0x0042BF00, (void*)&ulce0f0_MBF00);
    cm.mock(0x0042BDC0, (void*)&ulce0f0_MBDC0);
    cm.sites({0x004CE107, 0x004CE117, 0x004CE124, 0x004CE134, 0x004CE144, 0x004CE14F, 0x004CE15F, 0x004CE16A, 0x004CE175, 0x004CE180, 0x004CE18B, 0x004CE199,
              0x004CE1A7, 0x004CE1B5, 0x004CE1C3, 0x004CE1D1, 0x004CE1DC, 0x004CE1E7, 0x004CE1F2, 0x004CE1FD, 0x004CE277, 0x004CE2A5, 0x004CE2C5, 0x004CE2D8, 0x004CE308});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, ulce0f0_Veh);
    g_ulce0f0_armed = true;
    lab::MockVT vtSelf, vtOwner, vtR, vtL, vtE, vtO;
    vtSelf.set(2, (void*)&ulce0f0_V2);
    vtOwner.set(58, (void*)&ulce0f0_V58);
    vtR.set(34, (void*)&ulce0f0_V34);
    vtL.set(5, (void*)&ulce0f0_L5);
    vtL.set(18, (void*)&ulce0f0_L18);
    vtL.set(20, (void*)&ulce0f0_L20);
    vtE.set(5, (void*)&ulce0f0_E5);
    vtE.set(18, (void*)&ulce0f0_E18);
    vtE.set(21, (void*)&ulce0f0_E21);
    vtO.set(1, (void*)&ulce0f0_O1);
    alignas(16) uint8_t self[0x280], stream[0x10];
    g_ulce0f0_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(g_ulce0f0_owner, sizeof g_ulce0f0_owner);
    sc.add(g_ulce0f0_r, sizeof g_ulce0f0_r);
    sc.add(g_ulce0f0_list, sizeof g_ulce0f0_list);
    sc.add(g_ulce0f0_ent, sizeof g_ulce0f0_ent);
    sc.add(g_ulce0f0_obj, sizeof g_ulce0f0_obj);
    sc.global(0x006A8C88, 4);
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, g_ulce0f0_owner, sizeof g_ulce0f0_owner);
        lab::fill(c.rng, g_ulce0f0_r, sizeof g_ulce0f0_r);
        lab::fill(c.rng, g_ulce0f0_list, sizeof g_ulce0f0_list);
        lab::fill(c.rng, g_ulce0f0_ent, sizeof g_ulce0f0_ent);
        lab::fill(c.rng, g_ulce0f0_obj, sizeof g_ulce0f0_obj);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&ulce0f0_Handler);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x6B, vtE.slot);
        lab::putp(g_ulce0f0_owner, 0, vtOwner.slot);
        lab::putp(g_ulce0f0_r, 0, vtR.slot);
        lab::putp(g_ulce0f0_list, 0, vtL.slot);
        lab::putp(g_ulce0f0_obj, 0, vtO.slot);
        for (int k = 0; k < 4; ++k) lab::putp(g_ulce0f0_ent[k], 4, g_ulce0f0_obj);
        if (c.rng.coin()) self[0x263] = 0;
        lab::putp(self, 0x67, (c.rng.below(4) == 0) ? nullptr : (void*)g_ulce0f0_list);
        const int clearAt = (c.rng.below(6) == 0) ? 13 : -1;     // the 14th 0x0042BDC0 call is the one at 0x004CE277 (list count)
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_ulce0f0_nDword = 0; g_ulce0f0_clearAt = clearAt; return ((Fn)0x004CE0F0)(self, stream); },
                  [&] { g_ulce0f0_nDword = 0; g_ulce0f0_clearAt = clearAt; return h2::impl::CDoorBase_Save(self, nullptr, stream); });
    }
    g_ulce0f0_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
