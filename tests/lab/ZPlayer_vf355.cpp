// Differential test: ZPlayer_vf355 (0x0045EA30) against the original. Lab v2 + g_pSysInterface fixture (sysif.h); the collision object is a block at sys+0x18A0 -> +0x1C.
// __chkstk (0x5A1750) runs for real (plain CRT code). Direct calls mocked: 0x5C2080 (register call ECX = dst, EDX = src: logs and learns the frame base S = dst - 0x30),
// 0x45C710 (RET 16, logs the 12 bytes of B and A), 0x60ED20 (RET 4). Virtual: this (182 AL, 386 -> probe object, 258, 351, 366, 253 naked EAX pass-through), the collision object
// (18: 2 args, 19: 1 arg), the probe object (19: 4 args, AL, logs B/A/C and puts special floats into A). Frame pointers are logged relative to S; every mock that gets a frame
// pointer fills the room behind it to the frame end with memset + random dwords (R2; only 0x200 bytes in the single-stepped first 3000 cases).
// Paths: vf182 AL != 0 (straight to the tail), probe hit / no hit.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_vf355.cpp"

namespace {
uint8_t* g_base = nullptr;
constexpr uint32_t FRAME = 0x18054;
bool g_bigFill = false;
uint32_t g_al182 = 0, g_alHit = 0;
inline uint32_t relp(uint32_t p) { return g_base ? p - (uint32_t)(uintptr_t)g_base : 0xEEEEEEEEu; }
void fillFrom(uint32_t p) {
    uint8_t* e = g_base + FRAME;
    uint8_t* q = (uint8_t*)(uintptr_t)p;
    if (!g_base || q < g_base || q >= e) return;
    size_t n = (size_t)(e - q);
    if (!g_bigFill && n > 0x200) n = 0x200;
    memset(q, (int)(lab::ret32() & 0xFF), n);
    for (size_t i = 0; i < 3 && 4 * (i + 1) <= n; ++i) lab::put32(q, 4 * i, lab::ret32());
}
inline void logVec(uint32_t tag, uint32_t p) {
    const uint8_t* q = (const uint8_t*)(uintptr_t)p;
    lab::rec(tag, nullptr, relp(p), lab::get32(q, 0), lab::get32(q, 4), lab::get32(q, 8));
}
uint32_t __fastcall M5C2080(void* dst, void* src) {
    g_base = (uint8_t*)dst - 0x30;
    lab::rec(0x005C2080u, nullptr, relp((uint32_t)(uintptr_t)dst), (uint32_t)(uintptr_t)src);
    fillFrom((uint32_t)(uintptr_t)dst);
    return lab::ret32();
}
uint32_t __fastcall M45C710(void* self, void*, uint32_t edi, uint32_t z, uint32_t b, uint32_t a) {
    lab::rec(0x0045C710u, self, edi, z, relp(b), relp(a));
    logVec(0x1B, b);
    logVec(0x1A, a);
    fillFrom(a);
    return lab::ret32();
}
uint32_t __fastcall M182(void* self, void*) { lab::rec(182, self); return (lab::ret32() & 0xFFFFFF00u) | g_al182; }
uint32_t __fastcall M366(void* self, void*, uint32_t m, uint32_t p) {
    lab::rec(366, self, relp(m), relp(p));
    logVec(0x366, p);
    fillFrom(p);
    return lab::ret32();
}
uint32_t __cdecl H253(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(253, (void*)(uintptr_t)ecx);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M253() { __asm { push eax
                                          push ecx
                                          call H253
                                          add  esp, 8
                                          ret } }
uint32_t __fastcall MC18(void* self, void*, uint32_t p, uint32_t n) { lab::rec(0x2018, self, relp(p), n); fillFrom(p); return lab::ret32(); }
uint32_t __fastcall MC19(void* self, void*, uint32_t e) { lab::rec(0x2019, self, e); return lab::ret32(); }
uint32_t __fastcall MP19(void* self, void*, uint32_t t, uint32_t b, uint32_t a, uint32_t cc) {
    lab::rec(0x3019, self, t, relp(b), relp(a), relp(cc));
    logVec(0x301B, b);
    logVec(0x301A, a);
    logVec(0x301C, cc);
    fillFrom(b);
    uint8_t* q = (uint8_t*)(uintptr_t)a;
    for (int k = 0; k < 3; ++k) lab::put32(q, 4 * k, lab::specialF32q(lab::g_env.ret));
    return (lab::ret32() & 0xFFFFFF00u) | g_alHit;
}
}

LAB_TEST(0x0045EA30, 421, ZPlayer_vf355) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*);
    const Fn original = (Fn)0x0045EA30;
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.mock(0x0045C710, (void*)&M45C710);
    cm.mock(0x0060ED20, (void*)&lab::MockU32<0x0060ED20, uint32_t>::fn);
    cm.sites({0x0045EA63, 0x0045EAF3, 0x0045EAFC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x600];
    alignas(16) uint8_t mat[0x40];
    alignas(16) uint8_t pos[0x10];
    alignas(16) uint8_t hold[0x40];
    alignas(16) uint8_t col[0x40];
    alignas(16) uint8_t probe[0x40];
    lab::MockVT vtThis, vtC, vtP;
    vtThis.set(182, (void*)&M182);
    vtThis.set(386, (void*)&lab::MockPtr<386, uint32_t>::fn);
    vtThis.set(258, (void*)&lab::MockU32<258, uint32_t>::fn);
    vtThis.set(351, (void*)&lab::MockU32<351, uint32_t>::fn);
    vtThis.set(366, (void*)&M366);
    vtThis.set(253, (void*)&M253);
    vtC.set(18, (void*)&MC18);
    vtC.set(19, (void*)&MC19);
    vtP.set(19, (void*)&MP19);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mat, sizeof mat);
    sc.add(pos, sizeof pos);
    sc.add(hold, sizeof hold);
    sc.add(col, sizeof col);
    sc.add(probe, sizeof probe);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mat, sizeof mat);
        lab::fill(c.rng, pos, sizeof pos);
        for (int k = 0; k < 3; ++k) lab::put32(pos, 4 * k, lab::specialF32q(c.rng));
        lab::fill(c.rng, hold, sizeof hold);
        lab::fill(c.rng, col, sizeof col);
        lab::fill(c.rng, probe, sizeof probe);
        sys.fill(c.rng);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(col, 0, vtC.slot);
        lab::putp(probe, 0, vtP.slot);
        lab::putp(sys.blk, 0x18A0, hold);
        lab::putp(hold, 0x1C, col);
        lab::g_retPtrs.assign({probe});
        g_al182 = (i % 4 == 0) ? (c.rng.u32() | 1u) & 0xFFu : 0u;
        g_alHit = (i & 1) ? (c.rng.u32() | 1u) & 0xFFu : 0u;
        g_bigFill = c.traced >= 3000;
        lab::Both(c, sc, c.rng.u32(), [&] { g_base = nullptr; return original(self, mat, pos); },
                  [&] { g_base = nullptr; return h2::impl::ZPlayer_vf355(self, nullptr, mat, pos); });
    }
}
