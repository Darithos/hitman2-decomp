// Differential test: ZActor_vf347 (0x00469AE0) against the original code (RET 16: a1 = record index, a2 = key, a3/a4 = values). Lab v2 + global fixture (g_pInt3Handler 0x006A8C88).
//   * direct calls (call mocks, sites 0x00469B01 / 0x00469B1D): 0x00463580 (thiscall, RET 4: returns the entry block, whose two dwords are set equal to a3 / a4 about half of the time each, or null)
//     and 0x00463560 (thiscall, RET 0); the virtual call is this->vf9 (slot 9, RET 0), all mocked and logged.
//   * the record list at this+0x4BB[a1] is null or not; the 4-slot table at this+0x4D3 (16 bytes per slot) is driven into: a hit on slot k (key [this+0x4CF] and a2 both match), partial matches
//     (only the key or only a2: the original must not take them), a free slot (dword +8 == 0), and a FULL table (no hit, no free slot).
//   * FULL TABLE: the original then calls the handler global (or does INT3 when it is 0) and STORES THROUGH NULL ([8], [0xC]): untestable as a comparison (the null page cannot be mapped). Those
//     cases run ONLY THE ORIGINAL (traced for coverage) under vectored handlers that step over the INT3 and skip the two faulting 3-byte stores; the reimplementation is not run on them. The handler
//     mock is a NAKED pass-through (logs ECX, EDX and EAX = the handler address at entry, returns its entry EAX or a random value).
//   Compared (everything else): full EAX (a4 / the free-slot index), the call log, the post-state of this, the entry block.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf347.cpp"

namespace {
alignas(16) uint8_t g_self[0x600];
alignas(16) uint8_t g_ent[0x20];
lab::MockVT g_vt;
volatile bool g_armed = false;

uint32_t __cdecl H(uint32_t eaxIn, void* ecxIn, uint32_t edxIn) {
    lab::rec(0x006A8C88u, ecxIn, eaxIn, edxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Handler() {
    __asm {
        push edx
        push ecx
        push eax
        call H
        add  esp, 12
        ret
    }
}
// The trap flag reports an instruction only after the one before it completed; the first instruction after a handled exception is therefore not reported by the step handler: record it here
// (it does execute, or faults again and is skipped).
void MarkHit(DWORD eip) {
    lab::Ctx* cc = lab::g_cur;
    if (cc && eip >= cc->addr && eip - cc->addr < sizeof cc->hit) cc->hit[eip - cc->addr] = 1;
}
LONG CALLBACK Veh(EXCEPTION_POINTERS* e) {
    if (!g_armed) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* cx = e->ContextRecord;
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_BREAKPOINT) {
        if (cx->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) cx->Eip += 1;       // step over the int3 byte
        if ((DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress - 0x00469AE0u < 249u) cx->EFlags |= 0x100u;   // the original runs under the trap flag: keep tracing after the breakpoint (the step handler clears it again when not tracing)
        MarkHit(cx->Eip);
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && e->ExceptionRecord->NumberParameters > 1 && e->ExceptionRecord->ExceptionInformation[0] == 1) {
        const uintptr_t at = e->ExceptionRecord->ExceptionInformation[1];
        const uint8_t* ip = (const uint8_t*)(uintptr_t)cx->Eip;
        if ((at == 8 || at == 0xC) && ip[0] == 0x89 && (ip[1] & 0xC0) == 0x40 && ip[2] == at) { cx->Eip += 3; cx->EFlags |= 0x100u; MarkHit(cx->Eip); return EXCEPTION_CONTINUE_EXECUTION; }   // mov [esi+8|0xC], reg: skip the null store
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
uint32_t RdSelf(uint32_t off) { return lab::get32(g_self, off); }
} // namespace

LAB_TEST(0x00469AE0, 249, ZActor_vf347) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00469AE0;
    g_vt.set(9, (void*)&lab::MockU32<9>::fn);
    lab::g_retPtrs = {g_ent, nullptr};
    lab::CallMocks cm;
    cm.mock(0x00463580, (void*)&lab::MockPtr<0x00463580, uint32_t>::fn);
    cm.mock(0x00463560, (void*)&lab::MockU32<0x00463560>::fn);
    cm.sites({0x00469B01, 0x00469B1D});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, Veh);
    g_armed = true;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_ent, sizeof g_ent);
    sc.global(0x006A8C88, 4);
    long fullRuns = 0;
    for (int i = 0; i < 14000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_ent, sizeof g_ent);
        sc.randomizeGlobals(c.rng);
        lab::putp(g_self, 0, g_vt.slot);
        const uint32_t a1 = c.rng.below(8), a2 = (c.rng.below(8) == 0) ? 0u : c.rng.u32(), a3 = (c.rng.below(8) == 0) ? 0u : c.rng.u32(), a4 = (c.rng.below(8) == 0) ? 0u : c.rng.u32();
        const uint32_t key = RdSelf(0x4CF);
        lab::put32(g_self, 0x4BB + a1 * 4, c.rng.below(4) == 0 ? 0u : (c.rng.u32() | 0x10000u));        // the record list pointer for a1
        lab::put32(g_ent, 0, c.rng.coin() ? a3 : c.rng.u32());
        lab::put32(g_ent, 4, c.rng.coin() ? a4 : c.rng.u32());
        const uint32_t m = c.rng.below(10);
        for (uint32_t k = 0; k < 4; ++k) {
            const uint32_t b = 0x4D3 + 16 * k;
            const uint32_t r = c.rng.below(3);
            if (r == 0) { lab::put32(g_self, b, key);       lab::put32(g_self, b + 4, a2 ^ 1u); }        // only the key matches
            else if (r == 1) { lab::put32(g_self, b, key ^ 1u); lab::put32(g_self, b + 4, a2); }        // only a2 matches
            if (m < 6 && c.rng.coin()) lab::put32(g_self, b + 8, 0u);                                 // free slots
            if (m >= 6 && m < 8) lab::put32(g_self, b + 8, lab::get32(g_self, b + 8) | 1u);           // none free
        }
        if (m < 3) { const uint32_t k = c.rng.below(4); lab::put32(g_self, 0x4D3 + 16 * k, key); lab::put32(g_self, 0x4D7 + 16 * k, a2); }   // an exact hit
        bool hit = false, freeSlot = false;
        for (uint32_t k = 0; k < 4; ++k) {
            if (RdSelf(0x4D3 + 16 * k) == key && RdSelf(0x4D7 + 16 * k) == a2) hit = true;
            if (RdSelf(0x4DB + 16 * k) == 0) freeSlot = true;
        }
        // the free-slot search only runs when there is no hit; a full table = no hit and no free slot
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        if (!hit && !freeSlot) {
            ++fullRuns;
            lab::g_env.reset(c.rng.u32());
            lab::Orig(c, [&] { return original(g_self, a1, a2, a3, a4); });          // original only (see the header)
            continue;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1, a2, a3, a4); }, [&] { return h2::impl::ZActor_vf347(g_self, nullptr, a1, a2, a3, a4); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
    if (fullRuns < 100) c.fail("too few full-table cases (%ld)", fullRuns);
}
