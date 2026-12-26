// Differential test: ZTRACKLNKHM2_vf398 (0x0050B340) against the original code. Lab v2 + g_pSysInterface fixture (sysif.h). Direct callee 0x00424330 (GeomRefToPtr, 1 stack arg) is mocked with MockPtr
// (null about a fifth of the time: both early exits; it logs the engine ECX, so the three re-reads of the global are visible). All virtual slots are mocks in ONE MockVT shared by `this` and the objects:
//   34 (+0x88) / 36 (+0x90) / 37 (+0x94)  1 stack arg (a pointer into the caller's FRAME)        400 (+0x640) 2 args, 401 (+0x644) 3 args       207 (+0x33C) 2 args, float result in ST0
//   196 (+0x310, no args), 200 (+0x320, 1 arg), 399 (+0x63C, 1 arg): NAKED pass-through mocks that return their ENTRY EAX unchanged about half of the time (the original's EAX at those calls: the
//   vtable pointer / P0[0x14] / the vtable pointer), otherwise a scripted value (196: 8, 9 or random so the `cmp eax,8/9` paths are all driven; 200: an object of the pool).
// Frame (R2): the original's locals are 0x90 bytes (S+0x10..S+0xA0); the stack addresses differ between original and ours, so the mocks log only (pointer - &A) (the first frame pointer they see)
// and the BYTES behind the pointers (V1/V2 vectors, the 0x31-byte hit record R at S+0x28). In a quarter of the iterations every pointer-taking mock scribbles random bytes over the WHOLE rest of the
// frame behind its pointer (up to S+0xA0, including the slots the function reads back later) - original and reimplementation must stay equal, which they only do with the same frame layout and the
// same read-back points. The 400/401 mocks sometimes switch a1->0 to a second record or change P0's fields so the re-read of [a1] after the calls is visible.
// Hit result record H (S+0x6C, 0x34 bytes; 2026-12-26 after live play: H+0x1C / +0x24 / +0x2C were not written, ragdoll push 0): every mock that receives H (36: H, 37: H+0xC, 400, 401,
// 399) logs the CONTENT of H, every dword the original has defined at that point: before vf400 H+0x00..0x14, +0x1C (shooter ref), +0x2C (= 1); the 400 mock then writes H+0x18 / +0x24 /
// +0x30 (as the real vf400 always does; sometimes H+0x2C = 1 and H+0x0C..0x14), the 401 mock H+0x20 / +0x28 (as vf401); vf399 logs all 13 dwords (H+0x24 = the second vf196 result,
// stored after vf401). The 34 mock sometimes changes a1->0xC so the original's re-read of the shooter ref at 0x0050B4C1 is visible.
#include <initializer_list>
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf398.cpp"

namespace {
uint8_t* g_base = nullptr;
bool g_full = false;
uint8_t* g_a1 = nullptr;
uint8_t* g_p0A = nullptr;
uint8_t* g_p0B = nullptr;
uint8_t* g_objs[6];
inline uint32_t relp(uint32_t p) { return p - (uint32_t)(uintptr_t)g_base; }
void logBytes(uint32_t tag, uint32_t p, int n) {
    const uint8_t* q = (const uint8_t*)(uintptr_t)p;
    for (int i = 0; i < n; i += 4) { uint32_t v = 0; memcpy(&v, q + i, (n - i) >= 4 ? 4 : (n - i)); lab::g_env.log.push_back(v); }
    (void)tag;
}
void scribbleFrom(uint32_t p) {
    uint8_t* e = g_base + 0x90;
    uint8_t* q = (uint8_t*)(uintptr_t)p;
    if (q < g_base || q >= e) return;
    for (; q + 4 <= e; q += 4) lab::put32(q, 0, lab::ret32());
}
uint32_t pickF(lab::Rng& r) {
    if (r.below(8) == 0) return lab::specialF32(r);
    float f = r.f(-5.0f, 5.0f); uint32_t u; memcpy(&u, &f, 4); return u;
}
void logRec(uint32_t h, std::initializer_list<int> dw) {        // h = &H; dwords of H by index
    for (int k : dw) lab::g_env.log.push_back(lab::get32((void*)(uintptr_t)h, 4 * k));
}
bool isObj(uint32_t v) { for (uint8_t* o : g_objs) if ((uint32_t)(uintptr_t)o == v) return true; return false; }

uint32_t __fastcall M34(void* self, void*, uint32_t p) {
    if (!g_base) g_base = (uint8_t*)(uintptr_t)p;
    lab::rec(34, self, relp(p));
    logBytes(0, p, 12);
    if ((lab::ret32() & 3) == 0) lab::put32(g_a1, 0x0C, lab::ret32());       // the shooter ref changes behind the original's back: its re-read at 0x0050B4C1 is visible
    if (g_full) scribbleFrom(p);
    else { lab::put32((void*)(uintptr_t)p, 0, pickF(lab::g_env.ret)); lab::put32((void*)(uintptr_t)p, 4, pickF(lab::g_env.ret)); lab::put32((void*)(uintptr_t)p, 8, pickF(lab::g_env.ret)); }
    return lab::ret32();
}
template <unsigned SLOT> uint32_t __fastcall M1P(void* self, void*, uint32_t p) {        // 36 / 37: input vectors (36: &H, 37: &H + 0xC)
    lab::rec(SLOT, self, relp(p));
    logBytes(0, p, 12);
    logRec(SLOT == 36 ? p : p - 0x0C, {0, 1, 2, 3, 4, 5, 7, 11});
    if (g_full) scribbleFrom(p);
    return lab::ret32();
}
void sideEffects() {
    const uint32_t x = lab::ret32();
    if (x & 1) lab::putp(g_a1, 0, (x & 2) ? g_p0B : g_p0A);
    if (x & 4) lab::put32((x & 8) ? g_p0A : g_p0B, 0x28 + 4 * ((x >> 4) % 3), lab::ret32());
    if (x & 16 && !(x & 32)) lab::put32(g_p0A, 0x14, (x & 64) ? (uint32_t)(uintptr_t)g_objs[(x >> 8) % 4] : lab::ret32());
}
uint32_t __fastcall M400(void* self, void*, uint32_t p, uint32_t q) {
    lab::rec(400, self, relp(p), relp(q));
    logBytes(0, p, 12);
    logRec(p, {0, 1, 2, 3, 4, 5, 7, 11});
    logBytes(0, q, 0x31);
    if (g_full) { scribbleFrom(q); scribbleFrom(p); }
    const uint32_t w = lab::ret32();                                            // the real vf400 writes H+0x18 / +0x24 / +0x30 on every path
    lab::put32((void*)(uintptr_t)p, 0x18, lab::ret32());
    lab::put32((void*)(uintptr_t)p, 0x24, (w & 1) ? 0u : lab::ret32());         // 0 = the normal-bullet default path (0x0050BC80)
    lab::put32((void*)(uintptr_t)p, 0x30, lab::ret32() & 0xFF);
    if (w & 2) lab::put32((void*)(uintptr_t)p, 0x2C, 1u);
    if (w & 4) for (int k = 0x0C; k <= 0x14; k += 4) lab::put32((void*)(uintptr_t)p, k, pickF(lab::g_env.ret));
    sideEffects();
    return lab::ret32();
}
uint32_t __fastcall M401(void* self, void*, uint32_t p, uint32_t q, uint32_t r) {
    lab::rec(401, self, relp(p), relp(q), r);
    logBytes(0, p, 12);
    logRec(p, {0, 1, 2, 3, 4, 5, 6, 7, 9, 11, 12});
    logBytes(0, q, 0x31);
    if (g_full) { scribbleFrom(q); scribbleFrom(p); }
    lab::put32((void*)(uintptr_t)p, 0x20, lab::ret32());                        // the real vf401 writes H+0x20 / +0x28
    lab::put32((void*)(uintptr_t)p, 0x28, lab::ret32());
    sideEffects();
    return lab::ret32();
}
float __fastcall M207(void* self, void*, uint32_t a0, uint32_t a1) { lab::rec(207, self, a0, a1); return lab::retF(); }

uint32_t __cdecl H196(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(196, (void*)(uintptr_t)ecx);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    const uint32_t m = (r >> 1) & 7;
    return m < 3 ? 8u : (m < 5 ? 9u : lab::ret32());
}
__declspec(naked) void M196() { __asm { push eax
                                          push ecx
                                          call H196
                                          add  esp, 8
                                          ret } }
uint32_t __cdecl H200(uint32_t ecx, uint32_t eaxIn, uint32_t arg) {
    lab::rec(200, (void*)(uintptr_t)ecx, arg);
    const uint32_t r = lab::ret32();
    if ((r & 1) && isObj(eaxIn)) return eaxIn;                     // leak: only when the entry EAX (P0[0x14] raw) happens to be a valid object
    return (uint32_t)(uintptr_t)g_objs[(r >> 1) % 4];
}
__declspec(naked) void M200() { __asm { push dword ptr [esp + 4]
                                          push eax
                                          push ecx
                                          call H200
                                          add  esp, 12
                                          ret  4 } }
uint32_t __cdecl H399(uint32_t ecx, uint32_t eaxIn, uint32_t p) {
    lab::rec(399, (void*)(uintptr_t)ecx, relp(p));
    logBytes(0, p, 0x34);                                                       // the whole hit record H, all 13 dwords defined
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M399() { __asm { push dword ptr [esp + 4]
                                          push eax
                                          push ecx
                                          call H399
                                          add  esp, 12
                                          ret  4 } }
}

LAB_TEST(0x0050B340, 660, ZTRACKLNKHM2_vf398) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0050B340;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0050B363, 0x0050B381, 0x0050B39A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t a1[0x20];
    alignas(16) uint8_t p0A[0x40];
    alignas(16) uint8_t p0B[0x40];
    alignas(16) uint8_t objs[6][0x40];
    lab::MockVT vt;
    vt.set(34, (void*)&M34);
    vt.set(36, (void*)&M1P<36>);
    vt.set(37, (void*)&M1P<37>);
    vt.set(196, (void*)&M196);
    vt.set(200, (void*)&M200);
    vt.set(207, (void*)&M207);
    vt.set(399, (void*)&M399);
    vt.set(400, (void*)&M400);
    vt.set(401, (void*)&M401);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(p0A, sizeof p0A);
    sc.add(p0B, sizeof p0B);
    for (auto& o : objs) sc.add(o, sizeof o);
    sys.declare(sc);
    g_a1 = a1; g_p0A = p0A; g_p0B = p0B;
    for (int k = 0; k < 6; ++k) g_objs[k] = objs[k];
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, p0A, sizeof p0A);
        lab::fill(c.rng, p0B, sizeof p0B);
        for (auto& o : objs) lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        for (auto& o : objs) lab::putp(o, 0, vt.slot);
        lab::putp(a1, 0, p0A);
        if (c.rng.coin()) lab::putp(p0A, 0x14, objs[c.rng.below(4)]);
        for (int k = 0x0C; k <= 0x14; k += 4) lab::put32(p0A, k, pickF(c.rng));
        lab::g_retPtrs.assign({nullptr, objs[0], objs[1], objs[2], objs[3]});
        g_full = (i % 4) == 0;
        lab::Both(c, sc, c.rng.u32(), [&] { g_base = nullptr; return original(self, a1); },
                  [&] { g_base = nullptr; return h2::impl::ZTRACKLNKHM2_vf398(self, nullptr, a1); });
    }
}
