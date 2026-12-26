// Differential test: ZConditionList_vf139 (0x0046E9B0) against the original code. Everything the function calls is mocked:
//   Q = [this+0x18]: vf18 (writes buf: always the 12 bytes of the iterator state, sometimes the whole room to the end of the 0x218-byte frame) and vf21 (logs the 12 bytes of buf, returns the
//   next scripted entry block or 0), sysif (fixture sysif.h; slot 64 returns W), W's slot 66 = a cdecl sprintf mock that logs its arguments per format string (two doubles / a name pointer / none)
//   and writes a random NUL-terminated text (up to 0x1FF bytes, the room of the text buffer) into its destination, 0x00424330 (engine->GeomRefToPtr, direct-call mock: returns a geometry object
//   for ids with bit 31 set, an "O" object or null for the others), G->vf34 (writes V3: 12 bytes or the whole room to the end of the frame), O->vf9 (NAKED pass-through: returns its entry EAX
//   = O itself or the name-holder object), C->vf140 (NAKED pass-through, EAX at entry = &V3: stores a sentinel-normalised entry EAX or a random value into [E+0xC]), T->vf131 (logs V3, the text
//   and the colour). The mocks log the CONTENTS of the stack buffers (V3, buf, the text up to its NUL), never their addresses. Some mocks swap [this+0x18] to a second iterator object
//   (the original re-reads it before every vf21). The global string 0x00682EF4 is random with a NUL at a random position (0..0x3F). Early exit with a null Q returns the entry EAX
//   (compared through lab::EaxThunk with a random K), every other path returns 0. Run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZConditionList_vf139.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_Q[2][0x20];
alignas(16) uint8_t g_E[3][0x40];
alignas(16) uint8_t g_G[2][0x40];
alignas(16) uint8_t g_O[2][0x40];
alignas(16) uint8_t g_Y[2][0x20];
alignas(16) uint8_t g_W[0x20];
alignas(16) uint8_t g_C[0x20];
alignas(16) uint8_t g_T[0x20];
char g_names[2][0x20];
lab::MockVT g_qvt, g_gvt, g_ovt, g_wvt, g_cvt, g_tvt;
int g_next = 0, g_nElem = 0;
bool g_swapQ = false;

uint32_t hashText(const char* t) { uint32_t h = 2166136261u; for (int i = 0; i < 0x200; ++i) { h = (h ^ (uint8_t)t[i]) * 16777619u; if (!t[i]) break; } return h; }
void logBuf(const void* p, unsigned n) { for (unsigned k = 0; k < n; k += 4) lab::g_env.log.push_back(lab::get32(p, k)); }
void maybeSwapQ() { if (g_swapQ && (lab::ret32() & 3) == 0) lab::putp(g_self, 0x18, g_Q[lab::ret32() & 1]); }

void __fastcall Q18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (unsigned k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    if ((lab::ret32() & 3) == 0) { memset((uint8_t*)buf + 12, (int)lab::ret32(), 0x200); for (unsigned k = 0; k < 4; ++k) lab::put32(buf, 12 + 4 * (lab::ret32() % 0x80), lab::ret32()); }      // the whole room behind buf: 0x20C bytes
}
uint32_t __fastcall Q21(void* self, void*, void* buf) {
    lab::rec(21, self);
    logBuf(buf, 12);
    if ((lab::ret32() & 7) == 0) for (unsigned k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return g_next < g_nElem ? (uint32_t)(uintptr_t)g_E[g_next++] : 0u;
}
void* __fastcall SysVf64(void* self, void*) { lab::rec(64, self); return g_W; }
// cdecl sprintf mock: (w, txt, fmt, ...). fmt tells how many extra stack arguments were pushed.
int __cdecl Sprintf(void* w, char* txt, uint32_t fmt, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(66, w, fmt);
    if (fmt == 0x00686A18) { lab::g_env.log.push_back(a0); lab::g_env.log.push_back(a1); lab::g_env.log.push_back(a2); lab::g_env.log.push_back(a3); }
    else if (fmt == 0x00686A10) lab::g_env.log.push_back(a0);
    else if (fmt != 0x006869FC) lab::g_env.log.push_back(0xBADF0000u | fmt);
    const uint32_t len = lab::ret32() % 0x1FF;                            // 0 .. 0x1FE characters + NUL: within the 0x200 bytes of room
    memset(txt, 1 + (int)(lab::ret32() % 250), len);
    for (uint32_t k = 0; k < 4 && len; ++k) txt[lab::ret32() % len] = (char)(1 + lab::ret32() % 250);
    txt[len] = 0;
    return (int)lab::ret32();
}
void* __fastcall Geom(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    const uint32_t r = lab::ret32();
    if (id & 0x80000000u) return g_G[r & 1];                              // never null: dereferenced at once
    switch (r % 3) { case 0: return nullptr; case 1: return g_O[0]; default: return g_O[1]; }
}
void __fastcall G34(void* self, void*, void* v3) {
    lab::rec(34, self);
    const uint32_t m = lab::ret32() & 3;
    if (m == 0) { for (unsigned k = 0; k < 3; ++k) lab::put32(v3, 4 * k, lab::ret32()); }
    else if (m == 1) { memset(v3, (int)lab::ret32(), 0x218); for (unsigned k = 0; k < 4; ++k) lab::put32(v3, 4 * (lab::ret32() % 0x86), lab::ret32()); }            // the whole room behind V3: 0x218 bytes
}
uint32_t __cdecl LogO9(void* self, uint32_t eaxIn) {
    lab::rec(9, self, eaxIn == (uint32_t)(uintptr_t)self ? 1u : 3u);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : (uint32_t)(uintptr_t)g_Y[(r >> 1) & 1];
}
__declspec(naked) void O9() { __asm { push eax } __asm { push ecx } __asm { call LogO9 } __asm { add esp, 8 } __asm { ret } }
uint32_t __cdecl LogC140(void* self, uint32_t eaxIn, uint32_t* v3, const char* txt, uint32_t color, uint32_t str) {
    lab::rec(140, self, eaxIn == (uint32_t)(uintptr_t)v3 ? 1u : 3u, color, str);
    logBuf(v3, 12);
    lab::g_env.log.push_back(hashText(txt));
    const uint32_t r = lab::ret32();
    maybeSwapQ();
    return (r & 1) ? (eaxIn == (uint32_t)(uintptr_t)v3 ? 0xA5A5A5A5u : eaxIn) : lab::ret32();
}
__declspec(naked) void C140() {                                         // __thiscall(this, v3, txt, color, str): RET 0x10; ECX = this, EAX = entry EAX
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call LogC140
        add  esp, 24
        ret  16
    }
}
uint32_t __fastcall T131(void* self, void*, void* v3, const char* txt, uint32_t color) {
    lab::rec(131, self, color);
    logBuf(v3, 12);
    lab::g_env.log.push_back(hashText(txt));
    maybeSwapQ();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0046E9B0, 464, ZConditionList_vf139) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0046E9B0);
    const Fn original = th.as<Fn>();
    lab::SysIf sys;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&Geom);
    cm.sites({0x0046E9FF, 0x0046EA80});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_qvt.set(18, (void*)&Q18);  g_qvt.set(21, (void*)&Q21);
    g_gvt.set(34, (void*)&G34);
    g_ovt.set(9, (void*)&O9);  g_ovt.set(34, (void*)&G34);
    g_wvt.set(66, (void*)&Sprintf);
    g_cvt.set(140, (void*)&C140);
    g_tvt.set(131, (void*)&T131);
    sys.vt.set(64, (void*)&SysVf64);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_Q, sizeof g_Q);
    sc.add(g_E, sizeof g_E);
    sc.add(g_G, sizeof g_G);
    sc.add(g_O, sizeof g_O);
    sc.add(g_Y, sizeof g_Y);
    sc.add(g_W, sizeof g_W);
    sc.add(g_C, sizeof g_C);
    sc.add(g_T, sizeof g_T);
    sc.add(g_names, sizeof g_names);
    sys.declare(sc);
    sc.global(0x00682EF4, 0x40);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_Q, sizeof g_Q);
        lab::fill(c.rng, g_E, sizeof g_E);
        lab::fill(c.rng, g_G, sizeof g_G);
        lab::fill(c.rng, g_O, sizeof g_O);
        lab::fill(c.rng, g_Y, sizeof g_Y);
        lab::fill(c.rng, g_W, sizeof g_W);
        lab::fill(c.rng, g_C, sizeof g_C);
        lab::fill(c.rng, g_T, sizeof g_T);
        for (auto& n : g_names) { for (auto& ch : n) ch = (char)(1 + c.rng.below(250)); n[c.rng.below(0x20)] = 0; n[0x1F] = 0; }
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        // the global default string: NUL at a random position
        {
            const uint32_t p = c.rng.below(5) == 0 ? 0 : c.rng.below(0x3F);
            for (uint32_t k = 0; k < p; ++k) if (sc.getG<uint8_t>(0x00682EF4 + k) == 0) sc.setG<uint8_t>(0x00682EF4 + k, 1);
            sc.setG<uint8_t>(0x00682EF4 + p, 0);
        }
        for (auto& q : g_Q) lab::putp(q, 0, g_qvt.slot);
        for (auto& g : g_G) lab::putp(g, 0, g_gvt.slot);
        for (auto& o : g_O) { lab::putp(o, 0, g_ovt.slot); lab::putp(o, 4, g_names[c.rng.below(2)]); }
        for (int k = 0; k < 2; ++k) { lab::putp(g_Y[k], 0, g_gvt.slot); lab::putp(g_Y[k], 4, c.rng.below(3) == 0 ? nullptr : (void*)g_names[k]); }
        lab::putp(g_W, 0, g_wvt.slot);
        lab::putp(g_C, 0, g_cvt.slot);
        lab::putp(g_T, 0, g_tvt.slot);
        lab::putp(sys.blk, 0x98, sys.engine);
        lab::putp(sys.engine, 0xAD8, g_C);
        g_nElem = (int)c.rng.below(4);
        for (int k = 0; k < 3; ++k) {
            uint8_t* e = g_E[k];
            lab::put32(e, 0, c.rng.u32() | 0x80000000u);                         // id of the geometry (never null)
            lab::put32(e, 0x20, c.rng.below(3) == 0 ? 0u : (c.rng.u32() & 0x7FFFFFFFu) | 1u);
            lab::putp(e, 0xC, c.rng.below(2) == 0 ? nullptr : (void*)g_T);
            uint32_t f0, f1;
            switch (c.rng.below(5)) { case 0: f0 = 0; f1 = 0; break; case 1: f0 = 0; f1 = lab::specialF32(c.rng); break; case 2: f0 = lab::specialF32(c.rng); f1 = 0; break; case 3: f0 = 0x80000000u; f1 = 0x80000000u; break; default: f0 = lab::specialF32(c.rng); f1 = lab::specialF32(c.rng); }
            lab::put32(e, 0x10, f0);
            lab::put32(e, 0x14, f1);
        }
        lab::putp(g_self, 0x18, c.rng.below(8) == 0 ? nullptr : (void*)g_Q[0]);
        g_swapQ = c.rng.below(2) != 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { g_next = 0; return original(g_self); },
                  [&] { g_next = 0; return h2::impl::ZConditionList_vf139(g_self, k); });
    }
}
