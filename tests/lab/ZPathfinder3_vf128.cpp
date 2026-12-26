// Differential test: ZPathfinder3_vf128 (0x0059ACE0) against the original code. Lab v2 + g_pSysInterface fixture (sysif.h) + global 0x006A8C88 (assert handler: a logging mock or null = INT3,
// resumed by a vectored handler in both runs and logged). Direct calls mocked (calls.txt): 0x59BEF0 (3 stack args; the frame pointers Q1/Q2: it logs (pointer - &Q1) and the 6 dwords behind them
// and in half of the iterations scribbles over the whole rest of the frame behind &Q1 AFTER logging - the original reads Q1/Q2 back from the frame after the call), 0x59A040, 0x4DFA10 (cdecl
// allocator -> a block), 0x424320 (null / objects whose +0x54 holds an object with a slot-70 mock or null), 0x599730 / 0x599750 (ring-buffer iteration over 0..4 scripted nodes in blocks, the key
// at node+4 equals a1 for 0..2 of them), 0x599780 (AL result scripted per call with random upper bits; logs the 11 dwords of the frame record it is given and sometimes changes rec.idx so the
// re-read of [esp+0x28] is observable), 0x598CD0. The x87 sequence (fld/fxch/fadd/fstp) runs on random floats incl. NaN / denormals / infinities in both. The stack addresses differ between
// original and ours: mocks log (pointer - frame base). The INT3 handler of this test also re-arms the tracer's trap flag and marks the first instruction after the INT3 as executed (the tracer
// would otherwise not see the `jmp` / `pop edi` that follow the INT3 bytes at 0x59AE4F / 0x59AF1D, which are not in the Ghidra listing as part of the function body but execute unconditionally).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZPathfinder3_vf128.cpp"

namespace {
uint8_t* g_base = nullptr;
bool g_scribble = false, g_rzero = false;
int g_c780 = 0, g_add1 = 0, g_add2 = 0;
uint32_t g_N = 0, g_it = 0;
uint8_t* g_nodes[4];
uint8_t* g_blk = nullptr;
int g_bp = 0;
inline uint32_t relp(uint32_t p) { return p - (uint32_t)(uintptr_t)g_base; }
void logDw(const void* p, int n) { for (int i = 0; i < n; ++i) lab::g_env.log.push_back(lab::get32(p, 4 * i)); }

LONG CALLBACK SkipBreak(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (*reinterpret_cast<const uint8_t*>(e->ContextRecord->Eip) == 0xCC) e->ContextRecord->Eip += 1;
    ++g_bp;
    // The single-step tracer loses the trap flag across the breakpoint exception: re-arm it (a spurious step is cleaned up by the runner when not tracing) and mark the first instruction after
    // the INT3 (it executes unconditionally, but no trap fires before it) as seen.
    e->ContextRecord->EFlags |= 0x100u;
    if (lab::g_cur && e->ContextRecord->Eip >= lab::g_cur->addr && e->ContextRecord->Eip - lab::g_cur->addr < sizeof lab::g_cur->hit) lab::g_cur->hit[e->ContextRecord->Eip - lab::g_cur->addr] = 1;
    lab::rec(0xCCCCCCCCu, nullptr);
    return EXCEPTION_CONTINUE_EXECUTION;
}
void __cdecl Hook() { lab::rec(0x006A8C88u, nullptr); }

uint32_t __fastcall M_Query(void* self, void*, uint32_t p1, uint32_t p2, uint32_t v) {                // 0x0059BEF0
    g_base = (uint8_t*)(uintptr_t)p1;
    lab::rec(0x0059BEF0u, self, relp(p1), relp(p2), v);
    logDw((void*)(uintptr_t)p1, 3);
    logDw((void*)(uintptr_t)p2, 3);
    if (g_scribble) for (int i = 0; i < 0x44; i += 4) lab::put32(g_base, i, lab::ret32());
    const uint32_t r = lab::ret32();
    return g_rzero ? 0u : (r | 1u);
}
uint32_t __fastcall M_First(void* self, void*) {                                                       // 0x00599730
    lab::rec(0x00599730u, self);
    g_it = 0;
    return g_N > 0 ? (g_it = 1, (uint32_t)(uintptr_t)g_nodes[0]) : 0u;
}
uint32_t __fastcall M_Next(void* self, void*) {                                                        // 0x00599750
    lab::rec(0x00599750u, self);
    return g_it < g_N ? (uint32_t)(uintptr_t)g_nodes[g_it++] : 0u;
}
uint32_t __fastcall M_Add(void* self, void*, uint32_t p) {                                             // 0x00599780
    g_base = (uint8_t*)(uintptr_t)p - 0x18;
    lab::rec(0x00599780u, self, relp(p));
    logDw((void*)(uintptr_t)p, 11);
    const uint32_t x = lab::ret32();
    if ((x & 3) == 0) lab::put32((void*)(uintptr_t)p, 0, lab::ret32());                                // the list may rewrite rec.idx
    const int ok = (++g_c780 == 1) ? g_add1 : g_add2;
    return (lab::ret32() & 0xFFFFFF00u) | (ok ? (1u + ((x >> 8) & 0x7E)) : 0u);
}
uint32_t __cdecl M_Alloc(uint32_t size) { lab::rec(0x004DFA10u, nullptr, size); return (uint32_t)(uintptr_t)g_blk; }
}

LAB_TEST(0x0059ACE0, 600, ZPathfinder3_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const float*, const float*, uint32_t);
    const Fn original = (Fn)0x0059ACE0;
    lab::CallMocks cm;
    cm.mock(0x0059BEF0, (void*)&M_Query);
    cm.mock(0x0059A040, (void*)&lab::MockU32<0x0059A040, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&M_Alloc);
    cm.mock(0x00424320, (void*)&lab::MockPtr<0x00424320, uint32_t>::fn);
    cm.mock(0x00599730, (void*)&M_First);
    cm.mock(0x00599750, (void*)&M_Next);
    cm.mock(0x00599780, (void*)&M_Add);
    cm.mock(0x00598CD0, (void*)&lab::MockU32<0x00598CD0, uint32_t>::fn);
    cm.sites({0x0059AD5D, 0x0059AD6D, 0x0059AD76, 0x0059ADC9, 0x0059ADF0, 0x0059AE0B, 0x0059AE2F, 0x0059AE44, 0x0059AEE3, 0x0059AEF0, 0x0059AEFD});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, SkipBreak);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t nodes[4][0x30];
    alignas(16) uint8_t blk[0x40];
    alignas(16) uint8_t objG[2][0x80];
    alignas(16) uint8_t objC[0x40];
    alignas(16) float p1[4], p2[4];
    lab::MockVT vt;
    vt.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (auto& n : nodes) sc.add(n, sizeof n);
    sc.add(blk, sizeof blk);
    for (auto& o : objG) sc.add(o, sizeof o);
    sc.add(objC, sizeof objC);
    sc.add(p1, sizeof p1);
    sc.add(p2, sizeof p2);
    sc.global(0x006A8C88, 4);
    sys.declare(sc);
    for (int k = 0; k < 4; ++k) g_nodes[k] = nodes[k];
    g_blk = blk;
    for (int i = 0; i < 24000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        lab::fill(c.rng, blk, sizeof blk);
        for (auto& o : objG) lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, objC, sizeof objC);
        for (int k = 0; k < 3; ++k) { p1[k] = c.rng.f(-100.0f, 100.0f); p2[k] = c.rng.f(-100.0f, 100.0f); }
        if (c.rng.below(5) == 0) { lab::put32(p1, 4, lab::specialF32(c.rng)); }
        if (c.rng.below(5) == 0) { lab::put32(p2, 4, lab::specialF32(c.rng)); }
        if (c.rng.below(8) == 0) { lab::put32(p1, 0, lab::specialF32(c.rng)); lab::put32(p2, 8, lab::specialF32(c.rng)); }
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(4) ? (uint32_t)(uintptr_t)&Hook : 0u);
        lab::putp(objG[0], 0x54, objC);
        lab::putp(objG[1], 0x54, nullptr);
        lab::putp(objC, 0, vt.slot);
        lab::putp(self, 0x78, c.rng.below(10) == 0 ? nullptr : (void*)list);
        self[0x31] = c.rng.coin() ? (uint8_t)(1 + c.rng.below(255)) : 0;
        lab::putF(self, 0x20, c.rng.f(-3.0f, 3.0f));
        if (c.rng.below(8) == 0) lab::put32(self, 0x20, lab::specialF32(c.rng));
        uint32_t a1 = c.rng.u32();
        switch (c.rng.below(6)) { case 0: a1 = 0xFFFFFFFFu; break; case 1: a1 = 0; break; default: break; }
        g_N = c.rng.below(5);
        const int m1 = (int)c.rng.below(g_N + 2) - 1, m2 = c.rng.below(3) == 0 ? (int)c.rng.below(g_N + 1) - 1 : -1;     // indices whose key equals a1 (-1: none)
        for (uint32_t k = 0; k < 4; ++k) {
            const bool match = (int)k == m1 || (int)k == m2;
            lab::put32(nodes[k], 4, match ? a1 : (a1 ^ (1u + c.rng.below(0xFFFF))));
        }
        lab::g_retPtrs.assign({nullptr, objG[0], objG[1], objG[0], objG[1]});
        g_scribble = c.rng.coin();
        g_rzero = c.rng.below(3) == 0;
        g_add1 = c.rng.coin();
        g_add2 = c.rng.coin();
        const uint32_t a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { g_base = nullptr; g_c780 = 0; return original(self, a1, p1, p2, a4); },
                  [&] { g_base = nullptr; g_c780 = 0; return h2::impl::ZPathfinder3_vf128(self, nullptr, a1, p1, p2, a4); });
    }
    RemoveVectoredExceptionHandler(veh);
    if (g_bp == 0) c.fail("the INT3 paths were never taken");
}
