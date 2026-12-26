// Differential test: ZOnScreenDisplay_LoadInit3 (0x00561F20, ZOnScreenDisplay::LoadInit3, 1,021 bytes) against the original code. A function over 1,000 bytes, written as
// THREE path-group blocks of the one address (docs/FNLAB.md, last section); tools/lab_run.py merges their verdicts, cases and coverage.
// Every instruction runs on a case where the five lookups succeed (the function has one loop path: i = 0..21, i = 22; the `i > 22` arms are dead code whose
// branch instructions still execute), so the blocks split by WHAT varies, not by which instructions run:
//   _p1  lookups: GeomRefToPtr (0x00424330) returns null or one of three geom objects, FindEvent (geom slot 58) returns 0, a value, or its ENTRY EAX (the object):
//        both arms of the ten `test eax / jz`; the renderer slots return their entry EAX (the sys pointer) a quarter of the time.
//   _p2  x87 edges: GetSystem's float +0x94 and Y+0x44 are special floats (0, -0, +-1, denormal, max, NaNs incl. signalling, infinities), the ints at this+0x121..0x17C,
//        +0x1D5 and the renderer sizes are 0 / +-1 / INT_MIN / INT_MAX / random: FIMUL and the REAL __ftol overflow (low dword of the 64-bit FISTP), NaN -> 0.
//   _p3  aliasing: GetSystem returns this + off - 0x94 so its +0x94 is a field the function wrote before (0x5F9, 0x5FD, 0x669, 0x66D, the int table 0x121..0x17C just
//        rewritten by earlier loop passes) and [[this+0x659]+8] + 0x44 is this+0x5F9 / 0x5FD: proves the re-reads after stores.
// Mocked direct callees (RET n read in their asm): 0x00562860 GetSystem (__thiscall, RET; logs ECX), 0x005626E0 InitCompass (RET), 0x00563290 SetHealth (RET 4),
// 0x00424330 GeomRefToPtr (RET 4, receiver = g_pSysInterface->0x98), 0x005C2BE0 mreset (RET, ECX = this+0x5D1), 0x004DFA10 operator new (__cdecl; ECX loaded from a global
// before any use: a cdecl mock; bump allocator over one arena, reset before each side). __ftol (0x005A145C, three sites) stays REAL on both sides.
// Virtual: renderer (sys+0x170C) slots 44 / 45 (RET 0) and 33 (RET 4) and geom slot 58 (RET 4) are naked mocks that sometimes return their entry EAX unchanged (the
// reimplementation preloads EAX like the original); window (this+0x661) slot 139 (RET 4) and slot 142 (RET 8: logs the 8 bytes behind its pointer, then overwrites them).
// Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf, declared in EVERY block. EAX = the last GeomRefToPtr result, compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZOnScreenDisplay_LoadInit3.cpp"

namespace {
const size_t kLI3Arena = 0x3800;
uint8_t* g_li3Arena = nullptr;
uint32_t g_li3Bump = 0;
uint8_t* g_li3Self = nullptr;
uint8_t* g_li3Sys[2] = {};
uint8_t* g_li3Geom[3] = {};
int g_li3Mode = 1;

uint32_t LI3_Edge(uint32_t r) {
    static const uint32_t k[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 2u, 0xFFFFFFFEu, 0x00010000u};
    return (r & 7u) < 3u ? lab::ret32() : k[(r >> 3) % (sizeof k / sizeof k[0])];
}

uint32_t __fastcall LI3_MGetSystem(void* self, void*) {
    lab::rec(0x00562860, self);
    const uint32_t r = lab::ret32();
    if (g_li3Mode == 3 && (r & 3u) != 0u) {
        static const uint32_t off[] = {0x5F9, 0x5FD, 0x669, 0x66D, 0x179, 0x1D5};
        const uint32_t pick = (r >> 2) % 29u;   // 0..22: the int table, 23..28: the floats / single ints
        const uint32_t o = pick < 23u ? 0x121u + 4u * pick : off[pick - 23u];
        return (uint32_t)(uintptr_t)(g_li3Self + o - 0x94);
    }
    return (uint32_t)(uintptr_t)g_li3Sys[(r >> 4) & 1u];
}
uint32_t __fastcall LI3_MGeomRef(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0u) return 0u;
    return (uint32_t)(uintptr_t)g_li3Geom[(r >> 2) % 3u];
}
uint32_t __cdecl LI3_MNew(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t a = (n + 7u) & ~7u;
    if (g_li3Bump + a > kLI3Arena) return (uint32_t)(uintptr_t)g_li3Arena;
    const uint32_t p = (uint32_t)(uintptr_t)(g_li3Arena + g_li3Bump);
    g_li3Bump += a;
    return p;
}
uint32_t __fastcall LI3_MWin142(void* self, void*, uint32_t* p, uint32_t a) {
    lab::rec(142, self, p[0], p[1], a);
    p[0] = lab::ret32();
    p[1] = lab::ret32();
    return lab::ret32();
}
// Handlers of the naked mocks: entry EAX handed back unchanged a quarter of the time (a callee that returns without writing EAX).
uint32_t __cdecl LI3_H0(void* ecxv, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, ecxv);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0u) return eaxIn;
    return g_li3Mode == 2 ? LI3_Edge(r >> 2) : lab::ret32();
}
uint32_t __cdecl LI3_H1(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t arg) {
    lab::rec(id, ecxv, arg);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0u) return eaxIn;
    if ((r & 3u) == 1u) return 0u;
    return lab::ret32();
}
__declspec(naked) void LI3_MR44() {   // renderer slot 44, __thiscall, no stack args
    __asm {
        push 44
        push eax
        push ecx
        call LI3_H0
        add  esp, 12
        ret
    }
}
__declspec(naked) void LI3_MR45() {
    __asm {
        push 45
        push eax
        push ecx
        call LI3_H0
        add  esp, 12
        ret
    }
}
__declspec(naked) void LI3_MR33() {   // renderer slot 33, 1 stack arg, RET 4
    __asm {
        push dword ptr [esp + 4]
        push 33
        push eax
        push ecx
        call LI3_H1
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void LI3_MG58() {   // geom slot 58 (FindEvent), 1 stack arg, RET 4
    __asm {
        push dword ptr [esp + 4]
        push 58
        push eax
        push ecx
        call LI3_H1
        add  esp, 16
        ret  4
    }
}

void LI3_Run(lab::Ctx& c, int mode, int iterations) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00561F20;
    g_li3Mode = mode;
    lab::CallMocks cm;
    cm.mock(0x00562860, (void*)&LI3_MGetSystem);
    cm.mock(0x005626E0, (void*)&lab::MockU32<0x005626E0>::fn);
    cm.mock(0x00563290, (void*)&lab::MockU32<0x00563290, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&LI3_MGeomRef);
    cm.mock(0x005C2BE0, (void*)&lab::MockU32<0x005C2BE0>::fn);
    cm.mock(0x004DFA10, (void*)&LI3_MNew);
    cm.sites({0x00561F8A, 0x00561FE0, 0x00561FFD, 0x0056200B, 0x00562023, 0x00562058, 0x0056208D, 0x005620C2, 0x005620F7, 0x0056211F, 0x00562188, 0x005621AD,
              0x005621C0, 0x0056230A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);

    static uint8_t self[0x700];
    static uint8_t win[0x40], blkA[0x20], blkB[0x60], render[0x40], arena[kLI3Arena];
    static uint8_t sysobj[2][0x100], geom[3][0x20];
    static lab::SysIf sys;
    static lab::MockVT wvt, rvt, gvt;
    wvt.set(139, (void*)&lab::MockU32<139, uint32_t>::fn);
    wvt.set(142, (void*)&LI3_MWin142);
    rvt.set(44, (void*)&LI3_MR44);
    rvt.set(45, (void*)&LI3_MR45);
    rvt.set(33, (void*)&LI3_MR33);
    gvt.set(58, (void*)&LI3_MG58);
    g_li3Arena = arena;
    g_li3Self = self;
    g_li3Sys[0] = sysobj[0];
    g_li3Sys[1] = sysobj[1];
    for (int k = 0; k < 3; ++k) g_li3Geom[k] = geom[k];

    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(win, sizeof win);
    sc.add(blkA, sizeof blkA);
    sc.add(blkB, sizeof blkB);
    sc.add(render, sizeof render);
    sc.add(arena, sizeof arena);
    sc.add(sysobj, sizeof sysobj);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int it = 0; it < iterations; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, win, sizeof win);
        lab::fill(c.rng, blkA, sizeof blkA);
        lab::fill(c.rng, blkB, sizeof blkB);
        lab::fill(c.rng, render, sizeof render);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, sysobj, sizeof sysobj);
        lab::fill(c.rng, geom, sizeof geom);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x170C, render);
        lab::putp(render, 0, rvt.slot);
        lab::putp(win, 0, wvt.slot);
        for (int k = 0; k < 3; ++k) lab::putp(geom[k], 0, gvt.slot);
        lab::putp(self, 0x661, win);
        lab::putp(self, 0x659, blkA);
        lab::putp(blkA, 8, blkB);
        if (mode == 1) {
            for (int k = 0; k < 2; ++k) lab::putF(sysobj[k], 0x94, c.rng.f(0.25f, 4.0f));
            lab::putF(blkB, 0x44, c.rng.f(-100.0f, 100.0f));
            for (uint32_t o = 0x121; o <= 0x179; o += 4) lab::put32(self, o, c.rng.u32() % 2000u);
            lab::put32(self, 0x1D5, c.rng.u32() % 2000u);
        } else if (mode == 2) {
            for (int k = 0; k < 2; ++k) lab::put32(sysobj[k], 0x94, lab::specialF32(c.rng));
            lab::put32(blkB, 0x44, lab::specialF32(c.rng));
            for (uint32_t o = 0x121; o <= 0x179; o += 4) lab::put32(self, o, LI3_Edge(c.rng.u32()));
            lab::put32(self, 0x1D5, LI3_Edge(c.rng.u32()));
        } else {
            for (int k = 0; k < 2; ++k) lab::putF(sysobj[k], 0x94, c.rng.f(-4.0f, 4.0f));
            if (c.rng.coin()) lab::putp(blkA, 8, self + (c.rng.coin() ? 0x5F9 : 0x5FD) - 0x44);
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_li3Bump = 0; return original(self); },
                  [&] { g_li3Bump = 0; return h2::impl::ZOnScreenDisplay_LoadInit3(self, nullptr); });
    }
}
} // namespace

LAB_TEST(0x00561F20, 1021, ZOnScreenDisplay_LoadInit3_p1) { LI3_Run(c, 1, 700); }
LAB_TEST(0x00561F20, 1021, ZOnScreenDisplay_LoadInit3_p2) { LI3_Run(c, 2, 700); }
LAB_TEST(0x00561F20, 1021, ZOnScreenDisplay_LoadInit3_p3) { LI3_Run(c, 3, 700); }
