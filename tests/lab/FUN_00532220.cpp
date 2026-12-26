// Differential test: FUN_00532220 (0x00532220) against the original code. __thiscall, no stack argument, plain RET, x87 (ftol of two floats).
// EAX = AL (old byte this+0x278) over EAX0: compared in full. Mocks: 0x0054C590 (thiscall plain RET), this's MockVT slot 22 (1 arg), 0x00533080 (NAKED pass-through: returns its
// entry EAX unchanged / AL replaced / random, so the EAX preload is checked), M = [g_pSysInterface+0x1704] MockVT slot 14 (2 args, AL 0/1 with random upper bits),
// [this+0x22C] MockVT slot 217 (no argument: a small limit), 0x00422270 (thiscall plain RET on the engine object: returns the E block), E's MockVT slot 34 (2 args: writes the out
// dword 0 / nonzero), 0x005A145C (ftol: NAKED, pops ST0 into a double, logs its raw bits, returns a small scripted EAX and EDX), 0x005337E0 (thiscall RET 4). The copy source is
// [M+0x1324]; the destinations [this+0x238] / [this+0x23C] are two test blocks, or (1 in 8) this+0x270 so the copy overwrites the selector byte this+0x278 before its re-read.
// g_pSysInterface (0x006A8C64) is the lab::SysIf fixture. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00532220.cpp"

namespace {
uint8_t g_2220_m[0x1330];
uint8_t g_2220_w[0xC0];
uint8_t g_2220_e[0x10];
uint8_t g_2220_src[0x40];
uint8_t g_2220_da[0x40];
uint8_t g_2220_db[0x40];
double g_2220_st0;
uint32_t __fastcall v2220_C590(void* ecx, void*) { lab::rec(0x0054C590, ecx); return lab::ret32(); }
uint32_t __fastcall v2220_V22(void* ecx, void*, uint32_t a) { lab::rec(0x00532222, ecx, a); return lab::ret32(); }
uint32_t __cdecl v2220_H3080(uint32_t eaxIn, void* ecx) {
    lab::rec(0x00533080, ecx, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void v2220_C3080() { __asm { push ecx
                                              push eax
                                              call v2220_H3080
                                              add  esp, 8
                                              ret } }
uint32_t __fastcall v2220_M14(void* ecx, void*, uint32_t a, uint32_t b) {
    lab::rec(0x00532214, ecx, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __fastcall v2220_W217(void* ecx, void*) { lab::rec(0x00532217, ecx); return lab::ret32() % 0x300u; }
uint32_t __fastcall v2220_C2270(void* ecx, void*) { lab::rec(0x00422270, ecx); return (uint32_t)(uintptr_t)g_2220_e; }
uint32_t __fastcall v2220_E34(void* ecx, void*, uint32_t s, uint32_t out) {
    lab::rec(0x00532234, ecx, s);
    const uint32_t r = lab::ret32();
    *reinterpret_cast<uint32_t*>((uintptr_t)out) = (r & 1) ? 0u : (r | 2u);
    return lab::ret32();
}
uint32_t __fastcall v2220_C37E0(void* ecx, void*, uint32_t a) { lab::rec(0x005337E0, ecx, a); return lab::ret32(); }
uint32_t __cdecl v2220_HFtol() {
    uint32_t lo, hi;
    std::memcpy(&lo, &g_2220_st0, 4);
    std::memcpy(&hi, reinterpret_cast<uint8_t*>(&g_2220_st0) + 4, 4);
    lab::rec(0x005A145C, nullptr, lo, hi);
    return (lab::ret32() % 0x300u) - 0x80u;
}
__declspec(naked) void v2220_CFtol() { __asm { fstp qword ptr [g_2220_st0]
                                              call v2220_HFtol
                                              mov  edx, eax
                                              ret } }
__declspec(noinline) uint32_t v2220_Drive(void* fn, void* self) {
    uint32_t r;
    __asm {
        fnclex
        mov  ecx, self
        call fn
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x00532220, 369, FUN_00532220) {
    lab::CallMocks cm;
    cm.mock(0x0054C590, (void*)&v2220_C590);
    cm.mock(0x00533080, (void*)&v2220_C3080);
    cm.mock(0x00422270, (void*)&v2220_C2270);
    cm.mock(0x005A145C, (void*)&v2220_CFtol);
    cm.mock(0x005337E0, (void*)&v2220_C37E0);
    cm.sites({0x0053222F, 0x00532249, 0x0053228B, 0x005322C6, 0x005322D3, 0x005322E4, 0x00532311, 0x0053231E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, mvt, wvt, evt;
    vt.set(22, (void*)&v2220_V22);
    mvt.set(14, (void*)&v2220_M14);
    wvt.set(217, (void*)&v2220_W217);
    evt.set(34, (void*)&v2220_E34);
    alignas(16) uint8_t self[0x300];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    sc.add(g_2220_m, sizeof g_2220_m);
    sc.add(g_2220_w, sizeof g_2220_w);
    sc.add(g_2220_e, sizeof g_2220_e);
    sc.add(g_2220_src, sizeof g_2220_src);
    sc.add(g_2220_da, sizeof g_2220_da);
    sc.add(g_2220_db, sizeof g_2220_db);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::fill(c.rng, g_2220_m, sizeof g_2220_m);
        lab::fill(c.rng, g_2220_w, sizeof g_2220_w);
        lab::fill(c.rng, g_2220_e, sizeof g_2220_e);
        lab::fill(c.rng, g_2220_src, sizeof g_2220_src);
        lab::fill(c.rng, g_2220_da, sizeof g_2220_da);
        lab::fill(c.rng, g_2220_db, sizeof g_2220_db);
        lab::putp(self, 0, vt.slot);
        lab::putp(g_2220_m, 0, mvt.slot);
        lab::putp(g_2220_w, 0, wvt.slot);
        lab::putp(g_2220_e, 0, evt.slot);
        lab::putp(sys.blk, 0x1704, g_2220_m);
        lab::putp(g_2220_m, 0x1324, g_2220_src);
        lab::putp(self, 0x22C, g_2220_w);
        if (c.rng.below(3) == 0) lab::put32(self, 0x7A, 0x3F800000u);
        if (c.rng.below(2) == 0) lab::put32(self, 0x248, 0u);
        if (c.rng.below(2) == 0) self[0x278] = 0;
        if (c.rng.below(8) == 0) {
            lab::putp(self, 0x238, self + 0x270);
            lab::putp(self, 0x23C, self + 0x270);
            lab::put32(self, 0x240, c.rng.below(0x11));
        } else {
            lab::putp(self, 0x238, g_2220_da);
            lab::putp(self, 0x23C, g_2220_db);
            lab::put32(self, 0x240, c.rng.below(0x41));
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return v2220_Drive((void*)0x00532220, self); },
                  [&] { return v2220_Drive((void*)&h2::impl::FUN_00532220, self); });
    }
}
