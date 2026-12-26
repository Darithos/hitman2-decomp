// Differential test: CIngameMap_End (0x0053F2D0, __thiscall, no stack argument, plain RET; mid-function null-handler `call eax` / INT3) against the original code.
// Direct callees mocked (__fastcall mocks that log ECX and every popped dword): 0x0041CBC0 (naked, ECX preserved like the real getter; random AL: both branches), 0x00424330 (RET 4; returns the block B, whose +0x30 gets
// the 0x400 flag), 0x0053F7F0, 0x00542100, 0x0053F420 (no stack argument), 0x00422270 (returns the block G). 0x005C2BE0 (identity matrix into the frame local) runs FOR REAL.
// Virtual: B slot 48 (RET 4), G slot 34 (RET 8: logs the string address, writes a scripted dword into the ref local), B slot 30 (RET 8: NAKED, logs the 9 dwords of the matrix and
// the 3 of the vector it is handed (never their stack addresses) and EAX - &M (0 when EAX is preloaded like the original); returns that difference / AL-replaced / random).
// The null handler [0x006A8C88] is a naked mock that logs ECX and EAX - handler (0 when entered like the original); the null case (INT3 at +0xC8) is not driven: the coverage
// tracer records nothing after a resumed INT3 (cov_waiver). Globals: g_pSysInterface (lab::SysIf), 0x006A8C88 (declared; the mock handler's address, or null never).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CIngameMap_End.cpp"

namespace {
uint8_t* g_b_53f2d0 = nullptr;
uint8_t* g_g_53f2d0 = nullptr;
uint32_t g_eax30_53f2d0 = 0;
uint32_t __cdecl Hcbc0_53f2d0(void* ecxIn) { lab::rec(0x0041CBC0u, ecxIn); return lab::ret32(); }
__declspec(naked) void Mcbc0_53f2d0() {   // like the real getter (`mov al,[ecx+0xBAA] ; ret`): ECX preserved (the null handler is entered with it)
    __asm {
        push ecx
        push ecx
        call Hcbc0_53f2d0
        add  esp, 4
        pop  ecx
        ret
    }
}
uint32_t __fastcall M424330_53f2d0(void* self, void*, uint32_t a) { lab::rec(0x00424330u, self, a); return (uint32_t)(uintptr_t)g_b_53f2d0; }
uint32_t __fastcall M422270_53f2d0(void* self, void*) { lab::rec(0x00422270u, self); return (uint32_t)(uintptr_t)g_g_53f2d0; }
uint32_t __fastcall M34_53f2d0(void* self, void*, uint32_t s, uint32_t* ref) {
    lab::rec(34, self, s, *ref);
    *ref = lab::ret32();
    return lab::ret32();
}
void __cdecl H30_53f2d0(void* ecxIn, uint32_t eaxIn, const uint32_t* m, const uint32_t* v) {
    lab::rec(30, ecxIn, eaxIn - (uint32_t)(uintptr_t)m);
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(m[k]);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(v[k]);
    const uint32_t d = eaxIn - (uint32_t)(uintptr_t)m;
    switch (lab::ret32() % 3) {
        case 0: g_eax30_53f2d0 = d; break;
        case 1: g_eax30_53f2d0 = (d & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_eax30_53f2d0 = lab::ret32(); break;
    }
}
__declspec(naked) void M30_53f2d0() {   // thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H30_53f2d0
        add  esp, 16
        mov  eax, dword ptr [g_eax30_53f2d0]
        ret  8
    }
}
void MHandler_53f2d0();
void __cdecl HH_53f2d0(void* ecxIn, uint32_t eaxIn) { lab::rec(0x006A8C88u, ecxIn, eaxIn - (uint32_t)(uintptr_t)&MHandler_53f2d0); }
__declspec(naked) void MHandler_53f2d0() {
    __asm {
        push eax
        push ecx
        call HH_53f2d0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0053F2D0, 331, CIngameMap_End) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0053F2D0;
    lab::CallMocks cm;
    cm.mock(0x0041CBC0, (void*)&Mcbc0_53f2d0);
    cm.mock(0x00424330, (void*)&M424330_53f2d0);
    cm.mock(0x0053F7F0, (void*)&lab::MockU32<0x0053F7F0>::fn);
    cm.mock(0x00542100, (void*)&lab::MockU32<0x00542100>::fn);
    cm.mock(0x0053F420, (void*)&lab::MockU32<0x0053F420>::fn);
    cm.mock(0x00422270, (void*)&M422270_53f2d0);
    cm.sites({0x0053F2F5, 0x0053F315, 0x0053F334, 0x0053F342, 0x0053F349, 0x0053F360, 0x0053F384, 0x0053F3A4, 0x0053F3D5});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t b[0x40];
    alignas(16) uint8_t g[0x40];
    g_b_53f2d0 = b;
    g_g_53f2d0 = g;
    lab::MockVT bvt, gvt;
    bvt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    bvt.set(30, (void*)&M30_53f2d0);
    gvt.set(34, (void*)&M34_53f2d0);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(b, sizeof b);
    sc.add(g, sizeof g);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, g, sizeof g);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&MHandler_53f2d0);
        lab::putp(b, 0, bvt.slot);
        lab::putp(g, 0, gvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CIngameMap_End(self, nullptr); });
    }
}
