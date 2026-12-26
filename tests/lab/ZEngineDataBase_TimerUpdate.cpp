// Differential test: ZEngineDataBase_TimerUpdate (0x00423DF0) against the original code (x87 FLD/FMUL + the real __ftol 0x005A145C: run at FNLAB_PC=24, 53 and 64).
//   * Q = this+0xC8: vf2 is a NAKED mock that logs its entry EAX (cur at the first call, the vtable pointer later) and ends the loop a third of the time; vf0 logs (node, due time).
//   * Timer list this+0xACC: 0..4 nodes; 0x0040D7D0 maps a node to null / one of two events / an event that ALIASES the system interface (e = sys+0x18: e+0x18 == sys+0x30, the
//     self-assignment guard). e fields drive every branch: the signed due-time test against sys[0x38] (return of the g_pSysInterface pointer), 0xB9C byte / 0x100 flag, e[0x1C]
//     limit, e[0x28], e[0x30] (stats block present or not), e[-4].
//   * 0x00424330 returns null or one of two geom objects g: g[8][0x3C] bit 0x800000 random, g[0x10] null or a block whose [0x10] is 0 / non-0; g.vf113 (writes the 0x80-byte stack
//     buffer and installs g[0x10]); 0x005B28D0 is a NAKED mock that leaves a scripted ECX; the int3 handler (global 0x006A8C88) is a NAKED mock that logs its entry ECX and EAX, or
//     0 (int3: a vectored handler steps over it for both runs).
//   * s.vf75 (64-bit timer, NAKED: logs entry EAX), [0x006A8C5C][0xC] (null or T; T.vf1 NAKED: logs entry EAX, returns a stats block + 4), 0x00424310, the 0x006A8C58 allocator
//     (vf7 NAKED with entry EAX = 0x00424310's result, G[2] range test, vf41) as in AddEventToUpdateLists.
//   * Stack buffers are logged as ids (first-appearance order).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_TimerUpdate.cpp"

namespace {
uintptr_t g_ids[16];
int g_nid = 0;
uint8_t* g_e[3] = {};
uint8_t* g_g[2] = {};
uint8_t* g_gsub10[2] = {};
uint8_t* g_stats = nullptr;
uint8_t* g_ev58 = nullptr;
void* g_fn = nullptr;
uint32_t norm(uint32_t p) {
    uint32_t spv;
    __asm { mov spv, esp }
    if (p - spv >= 0x8000) return p;
    for (int k = 0; k < g_nid; ++k) if (g_ids[k] == p) return 0x57AC0000u + k;
    if (g_nid < 16) g_ids[g_nid++] = p;
    return 0x57AC0000u + (g_nid - 1);
}
// generic naked-mock helper: logs (tag, self, entry EAX, a, b) and returns the entry EAX or a scripted value
uint32_t __cdecl HPass(uint32_t tag, void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(tag, self, norm(eaxIn), norm(a), b);
    const uint32_t r = lab::ret32();
    if (tag == 2) return (r % 3 == 0) ? 0u : ((r & 4) ? eaxIn : (r | 1u));
    if (tag == 0x14) return (uint32_t)(uintptr_t)(g_stats + 4);               // T.vf1
    if (tag == 7 && (r % 3) == 0) return 0u;                                 // G.vf7: 0 drives the function-pointer / vf41 paths
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void NQ2() { __asm { push 0
                                       push 0
                                       push eax
                                       push ecx
                                       push 2
                                       call HPass
                                       add  esp, 20
                                       ret } }
__declspec(naked) void NS75() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push eax
                                        push ecx
                                        push 75
                                        call HPass
                                        add  esp, 20
                                        ret  8 } }
__declspec(naked) void NT1() { __asm { push 0
                                       push dword ptr [esp + 8]
                                       push eax
                                       push ecx
                                       push 0x14
                                       call HPass
                                       add  esp, 20
                                       ret  4 } }
__declspec(naked) void NG7() { __asm { push 0
                                       push dword ptr [esp + 8]
                                       push eax
                                       push ecx
                                       push 7
                                       call HPass
                                       add  esp, 20
                                       ret  4 } }
__declspec(naked) void NFn() { __asm { push 0
                                       push 0
                                       push eax
                                       push ecx
                                       push 0xF0
                                       call HPass
                                       add  esp, 20
                                       ret } }
__declspec(naked) void NHandler() { __asm { push 0
                                            push 0
                                            push eax
                                            push ecx
                                            push 0x88
                                            call HPass
                                            add  esp, 20
                                            ret } }
uint32_t __cdecl H5B28D0(void* buf) {
    lab::rec(0x5B28D0u, nullptr, norm((uint32_t)(uintptr_t)buf), lab::get32(buf, 0), lab::get32(buf, 0x7C));
    return lab::ret32();
}
__declspec(naked) void N5B28D0() { __asm { push ecx
                                           call H5B28D0
                                           add  esp, 4
                                           mov  ecx, eax
                                           xor  eax, 0x5A5A5A5A
                                           ret } }
uint32_t __fastcall MVf113(uint8_t* g, void*, uint8_t* buf, uint32_t one) {
    lab::rec(113u, g, norm((uint32_t)(uintptr_t)buf), one);
    lab::put32(buf, 0, lab::ret32());
    lab::put32(buf, 0x7C, lab::ret32());
    const uint32_t r = lab::ret32();
    lab::putp(g, 0x10, g_gsub10[r & 1]);
    return lab::ret32();
}
uint32_t __fastcall M40D7D0(void* h, void*) {
    lab::rec(0x40D7D0u, h);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (uint32_t)(uintptr_t)g_e[r % 3];
}
uint32_t __fastcall M424330(void* self, void*, uint32_t id) {
    lab::rec(0x424330u, self, id);
    const uint32_t r = lab::ret32();
    return (r % 5 == 0) ? 0u : (uint32_t)(uintptr_t)g_g[r & 1];
}
uint32_t __fastcall MVf41(void* self, void*, uint32_t a) {
    lab::rec(41u, self, a);
    const uint32_t r = lab::ret32();
    lab::put32((void*)(uintptr_t)(a - 4), 0, (r & 1) ? 0u : lab::ret32());
    return lab::ret32();
}
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    lab::rec(0xCCu, nullptr);
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00423DF0, 763, ZEngineDataBase_TimerUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00423DF0;
    lab::CallMocks cm;
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x0041BCE0, (void*)&lab::MockU32<0x0041BCE0, uint32_t>::fn);
    cm.mock(0x005B28D0, (void*)&N5B28D0);
    cm.mock(0x00424B90, (void*)&lab::MockU32<0x00424B90, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00424B40, (void*)&lab::MockU32<0x00424B40, uint32_t>::fn);
    cm.sites({0x00423E3A, 0x00423E68, 0x00423E96, 0x00423EC2, 0x00423EFA, 0x00423FCD, 0x0042403D, 0x004240C0});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    static lab::MockVT qvt, gvt, tvt, avt;
    qvt.set(0, (void*)&lab::MockU32<0, uint32_t, uint32_t>::fn);
    qvt.set(2, (void*)&NQ2);
    gvt.set(113, (void*)&MVf113);
    tvt.set(1, (void*)&NT1);
    avt.set(7, (void*)&NG7);
    avt.set(41, (void*)&MVf41);
    g_fn = (void*)&NFn;
    static lab::SysIf sys;
    sys.vt.set(75, (void*)&NS75);
    alignas(16) static uint8_t self[0x5D40], node[4][0x20], ev[2][0x60], gob[2][0x20], gsub8[2][0x40], gsub10[2][0x20], gc[2][0x8], stats[0x40],
        g5c[0x20], tob[0x10], g58[0x20];
    for (int k = 0; k < 2; ++k) { g_g[k] = gob[k]; g_gsub10[k] = gsub10[k]; }
    g_stats = stats;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& b : node) sc.add(b, sizeof b);
    for (auto& b : ev) sc.add(b, sizeof b);
    for (auto& b : gob) sc.add(b, sizeof b);
    for (auto& b : gsub8) sc.add(b, sizeof b);
    for (auto& b : gsub10) sc.add(b, sizeof b);
    for (auto& b : gc) sc.add(b, sizeof b);
    sc.add(stats, sizeof stats);
    sc.add(tob, sizeof tob);
    sys.declare(sc);
    sc.globalPtr(0x006A8C5C, g5c, sizeof g5c);
    sc.globalPtr(0x006A8C58, g58, sizeof g58);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 3000; ++i) {
        sys.fill(c.rng);
        memset(self, 0, sizeof self);
        lab::fill(c.rng, self + 0xC0, 0x20);
        lab::fill(c.rng, self + 0xAC0, 0x20);
        lab::fill(c.rng, self + 0xB98, 0x8);
        lab::fill(c.rng, self + 0x5D20, 0x20);
        lab::putp(self, 0xC8, qvt.slot);
        if (c.rng.below(2)) self[0xB9C] = 0;
        // timer list
        const uint32_t nn = c.rng.below(5);
        lab::putp(self, 0xACC, nn ? (void*)node[0] : nullptr);
        for (uint32_t k = 0; k < 4; ++k) {
            lab::fill(c.rng, node[k], sizeof node[k]);
            lab::putp(node[k], 0x10, (k + 1 < nn) ? (void*)node[k + 1] : nullptr);
        }
        // events: two blocks (e = block + 8 so that e[-4] exists) and the alias case e = sys + 0x18
        g_e[0] = ev[0] + 8;
        g_e[1] = ev[1] + 8;
        g_e[2] = (c.rng.below(4) == 0) ? sys.blk + 0x18 : ev[c.rng.below(2)] + 8;
        const int32_t s38 = (int32_t)(c.rng.below(3) == 0 ? 0x7FFFFFFF : c.rng.u32());
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, ev[k], sizeof ev[k]);
        }
        lab::put32(sys.blk, 0x38, (uint32_t)s38);
        uint8_t* const es[3] = {ev[0] + 8, ev[1] + 8, sys.blk + 0x18};
        for (int k = 0; k < 3; ++k) {
            uint8_t* const e = es[k];
            const uint32_t r = c.rng.u32();
            if (k < 2) {
                switch (r % 4) {            // e[0x18] vs s[0x38]
                    case 0: lab::put32(e, 0x18, (uint32_t)s38); break;
                    case 1: lab::put32(e, 0x18, (uint32_t)(s38 - 1)); break;
                    default: lab::put32(e, 0x18, (uint32_t)(s38 - 1 - (int32_t)c.rng.below(100000))); break;
                }
            }
            const float f = (float)(int32_t)c.rng.below(2000) / 7.0f;
            uint32_t fb; memcpy(&fb, &f, 4);
            if (k < 2) lab::put32(e, 0x14, fb);
            lab::put32(e, 0x1C, (r & 0x10) ? 0u : (uint32_t)(int32_t)c.rng.below(4000) - 2000 + lab::get32(e, 0x18));
            if (r & 0x20) lab::put32(e, 0x28, 0);
            lab::putp(e, 0x30, (r & 0x40) ? nullptr : (void*)stats);
            if (r & 0x80) lab::put32(e, -4, 0);
        }
        // geoms
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, gob[k], sizeof gob[k]);
            lab::fill(c.rng, gsub8[k], sizeof gsub8[k]);
            lab::fill(c.rng, gsub10[k], sizeof gsub10[k]);
            lab::fill(c.rng, gc[k], sizeof gc[k]);
            lab::putp(gob[k], 0, gvt.slot);
            lab::putp(gob[k], 8, gsub8[k]);
            lab::putp(gob[k], 0xC, gc[k]);
            if (c.rng.below(3)) lab::put32(gsub8[k], 0x3C, lab::get32(gsub8[k], 0x3C) | 0x800000u);
            lab::putp(gob[k], 0x10, c.rng.below(3) == 0 ? nullptr : (void*)gsub10[k]);
            if (c.rng.below(3) == 0) lab::put32(gsub10[k], 0x10, 0);
        }
        lab::fill(c.rng, stats, sizeof stats);
        lab::fill(c.rng, tob, sizeof tob);
        lab::putp(tob, 0, tvt.slot);
        lab::fill(c.rng, g5c, sizeof g5c);
        lab::putp(g5c, 0xC, c.rng.below(3) == 0 ? nullptr : (void*)tob);
        lab::fill(c.rng, g58, sizeof g58);
        lab::putp(g58, 0, avt.slot);
        lab::putp(g58, 8, c.rng.below(3) == 0 ? nullptr : g_fn);
        {
            const uint32_t ev0 = (uint32_t)(uintptr_t)g_e[c.rng.below(3)];
            static const int32_t dlo[] = {-0x10, 0, 1};
            static const int32_t dhi[] = {0, 1, 0x10};
            lab::put32(g58, 0xC, ev0 + dlo[c.rng.below(3)]);
            lab::put32(g58, 0x10, ev0 + dhi[c.rng.below(3)]);
        }
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(4) == 0 ? 0u : (uint32_t)(uintptr_t)&NHandler);
        switch (c.rng.below(4)) {     // cur = this[0x5D2B]
            case 0: lab::put32(self, 0x5D2B, 0); break;
            case 1: lab::put32(self, 0x5D2B, (uint32_t)(uintptr_t)g_e[c.rng.below(3)]); break;
            default: lab::put32(self, 0x5D2B, c.rng.u32()); break;
        }
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { g_nid = 0; return original(self); },
                  [&] { g_nid = 0; return h2::impl::ZEngineDataBase_TimerUpdate(self, nullptr); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
