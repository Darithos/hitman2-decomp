// Differential test: ZIKLNKOBJ_vf240 (0x00470790) against the original code (an SEH-frame function: the frame only matters when an exception is raised, which the lab does not drive).
//   The list's add / count mocks sometimes swap this+0x1F1 to the other list object (same vtable), so every re-read of the field after a call is observable.
//   this+0x1F1 (the list pointer, unaligned) is NULL half of the time: then the __cdecl allocation (0x004DFA10, site 0x004707B5) and the list constructor (0x005AEDD0, RET 8, site 0x004707D3, returns
//   one of two list objects: the STORED value is its result) run. The list is a mock object: slot 1 = add(a1) (1 arg), slot 5 = count (no args; exactly 1 about half of the time, else a random full EAX).
//   When the count is 1 the original calls this->vf247 (slot 247, +0x3DC, no args) with EAX = 1: the slot is a NAKED pass-through mock that returns its ENTRY EAX unchanged half of the time, so the
//   reimplementation only matches if it preloads EAX = 1 (and ECX = this); the full EAX is compared.
//   ALLOCATION RETURNS NULL (original only): the original then stores 0 and reads [0] twice (a crash on page 0, which cannot be mapped). Those cases run the ORIGINAL ONLY, under a vectored handler
//   that answers the two faulting `mov eax,[ecx]` with the address of a mock list vtable and continues; nothing is compared there (the reimplementation would fault identically), it only gives the
//   coverage of `xor eax,eax` (0x004707DA).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf240.cpp"

namespace {
uint32_t g_allocRet = 0;
void* g_lvtSlot = nullptr;
volatile bool g_vehOn = false;
alignas(16) uint8_t g_list[2][0x40];
void* g_self = nullptr;
// A mock method that may swap this+0x1F1 between the two list objects (same vtable): the original re-reads the field before every use, so a stale pointer in the reimplementation logs another `this`.
void maybeSwap() {
    if ((lab::ret32() & 3) != 0) return;
    const uint32_t cur = lab::get32(g_self, 0x1F1);
    if (cur == (uint32_t)(uintptr_t)g_list[0]) lab::putp(g_self, 0x1F1, g_list[1]);
    else if (cur == (uint32_t)(uintptr_t)g_list[1]) lab::putp(g_self, 0x1F1, g_list[0]);
}
uint32_t __fastcall L1(void* self, void*, void* a1) {
    lab::rec(1u, self, a1);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return r;
}
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    return g_allocRet;
}
uint32_t __fastcall MCtor(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005AEDD0u, self, a, b);
    return (uint32_t)(uintptr_t)g_list[lab::ret32() & 1];
}
uint32_t __fastcall S5(void* self, void*) {
    lab::rec(5u, self);
    const uint32_t r = lab::ret32();
    const uint32_t v = lab::ret32();
    maybeSwap();
    return (r & 1) ? 1u : v;
}
uint32_t __cdecl H247(void* self, uint32_t eaxIn) {
    lab::rec(247u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M247() {              // __thiscall, RET 0: H247(ecx, eax)
    __asm {
        push eax
        push ecx
        call H247
        add  esp, 8
        ret
    }
}
LONG CALLBACK NullListVeh(EXCEPTION_POINTERS* e) {
    if (!g_vehOn || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    const DWORD eip = e->ContextRecord->Eip;
    if ((eip != 0x004707F4 && eip != 0x00470800) || e->ContextRecord->Ecx != 0) return EXCEPTION_CONTINUE_SEARCH;
    e->ContextRecord->Eax = (DWORD)(uintptr_t)g_lvtSlot;                       // `mov eax,[ecx]` would have loaded the list's vtable pointer
    e->ContextRecord->Eip = eip + 2;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00470790, 150, ZIKLNKOBJ_vf240) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00470790;
    lab::MockVT vt, lvt;
    vt.set(247, (void*)&M247);
    lvt.set(1, (void*)&L1);
    lvt.set(5, (void*)&S5);
    g_lvtSlot = lvt.slot;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005AEDD0, (void*)&MCtor);
    cm.sites({0x004707B5, 0x004707D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t a1blk[0x40];
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1blk, sizeof a1blk);
    sc.add(blk, sizeof blk);
    sc.add(g_list[0], 0x40);
    sc.add(g_list[1], 0x40);
    PVOID veh = AddVectoredExceptionHandler(1, NullListVeh);
    int nullRuns = 0;
    g_self = self;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1blk, sizeof a1blk);
        lab::fill(c.rng, blk, sizeof blk);
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, g_list[k], 0x40);
            lab::putp(g_list[k], 0, lvt.slot);
        }
        lab::putp(self, 0, vt.slot);
        lab::putp(blk, 0, lvt.slot);                                              // the raw allocation also looks like a list object (a wrong store is then a log mismatch, not a crash)
        const bool noList = c.rng.coin();
        lab::putp(self, 0x1F1, noList ? nullptr : (void*)g_list[c.rng.below(2)]);
        g_allocRet = (uint32_t)(uintptr_t)blk;
        const bool nullAlloc = noList && c.rng.below(6) == 0;
        if (nullAlloc) g_allocRet = 0;
        if (nullAlloc && nullRuns >= 40) continue;                               // a few runs are enough for the coverage of the original
        if (nullAlloc) {
            ++nullRuns;
            sc.save();
            lab::g_env.reset(c.rng.u32());
            g_vehOn = true;
            lab::Orig(c, [&] { return original(self, a1blk); });
            g_vehOn = false;
            sc.restore();
            continue;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1blk); }, [&] { return h2::impl::ZIKLNKOBJ_vf240(self, nullptr, a1blk); });
    }
    RemoveVectoredExceptionHandler(veh);
}
