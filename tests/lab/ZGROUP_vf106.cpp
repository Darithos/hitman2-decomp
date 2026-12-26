// Differential test: ZGROUP_vf106 (0x0043FA10) against the original code.
//   * Global fixture 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 is the engine object passed as ECX to the GeomRef thunks).
//   * this.vf105 (+0x1A4, 5 stack args) is a NAKED pass-through that returns null / its ENTRY EAX (the this-vtable pointer, logged: proves the preload) / a child object; the this-vtable
//     array itself is a valid "child object" for that case (its dword 0 points at the child vtable, its dword 2 is the list head).
//   * Direct calls mocked: GeomRef thunks 0x00424300 / 0x00424310 / 0x00424320 (RET 4; 0x424320 returns null or a geometry object block), the container O (stack object: logged as small ids)
//     0x005AE590 ctor, 0x005ADEC0 add, 0x005AE270 begin, 0x005AE2D0 next (writes the iterator), 0x005AE5C0 dtor, and 0x005BDB80 (RET 16), 0x005BBFA0 (RET 8) on the geometry object.
//   * Child vtable: vf30 (2 args), vf21 (iterator next, writes the local P); geometry objects' sub-object (+0x54): vf82, vf83.
//   * EAX = 0 or the child pointer (compared in full).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGROUP_vf106.cpp"

namespace {
uint8_t* g_child[2] = {};
uint8_t* g_geo[3] = {};
uintptr_t g_ids[8];
int g_nid = 0;
uint32_t norm(const void* p) {
    uint32_t spv;
    __asm { mov spv, esp }
    const uintptr_t d = (uintptr_t)p - spv;
    if (d >= 0x4000) return (uint32_t)(uintptr_t)p;
    for (int k = 0; k < g_nid; ++k) if (g_ids[k] == (uintptr_t)p) return 0x57AC0000u + k;
    if (g_nid < 8) g_ids[g_nid++] = (uintptr_t)p;
    return 0x57AC0000u + (g_nid - 1);
}
uint32_t __fastcall M5AE590(void* self, void*) { lab::rec(0x5AE590u, nullptr, norm(self)); return lab::ret32(); }
uint32_t __fastcall M5AE5C0(void* self, void*) { lab::rec(0x5AE5C0u, nullptr, norm(self)); return lab::ret32(); }
uint32_t __fastcall M5ADEC0(void* self, void*, uint32_t a) { lab::rec(0x5ADEC0u, nullptr, norm(self), a); return lab::ret32(); }
uint32_t __fastcall M5AE270(void* self, void*, uint8_t* x) {
    lab::rec(0x5AE270u, nullptr, norm(self));
    for (int k = 0; k < 3; ++k) lab::put32(x, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5AE2D0(void* self, void*, uint8_t* x) {
    lab::rec(0x5AE2D0u, nullptr, norm(self), lab::get32(x, 0), lab::get32(x, 4), lab::get32(x, 8));
    const uint32_t r = lab::ret32();
    lab::put32(x, 0, (r % 4 == 0) ? 0u : (r | 1u));
    lab::put32(x, 4, lab::ret32());
    lab::put32(x, 8, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, uint8_t* p) {              // child.vf21(&P): P is a stack local; write the next list value
    lab::rec(21u, self);
    const uint32_t r = lab::ret32();
    lab::put32(p, 0, (r % 3 == 0) ? 0u : (r | 1u));
    return lab::ret32();
}
uint32_t __fastcall M4300(void* self, void*, uint32_t a) { lab::rec(0x424300u, self, a); return lab::ret32(); }
uint32_t __fastcall M4310(void* self, void*, uint32_t a) { lab::rec(0x424310u, self, a); return lab::ret32(); }
uint32_t __fastcall M4320(void* self, void*, uint32_t a) {
    lab::rec(0x424320u, self, a);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (uint32_t)(uintptr_t)g_geo[r % 3];
}
uint32_t __cdecl H105(void* self, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    lab::rec(105u, self, (uint32_t)(eaxIn == lab::get32(self, 0)), a, b, c, d, e);
    const uint32_t r = lab::ret32();
    if (r % 4 == 0) return 0;
    if (r % 4 == 1) return eaxIn;
    return (uint32_t)(uintptr_t)g_child[r % 2];
}
__declspec(naked) void N105() {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        call H105
        add  esp, 28
        ret  20
    }
}
} // namespace

LAB_TEST(0x0043FA10, 577, ZGROUP_vf106) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043FA10;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M4310);
    cm.mock(0x005AE590, (void*)&M5AE590);
    cm.mock(0x00424300, (void*)&M4300);
    cm.mock(0x005ADEC0, (void*)&M5ADEC0);
    cm.mock(0x005AE270, (void*)&M5AE270);
    cm.mock(0x005AE2D0, (void*)&M5AE2D0);
    cm.mock(0x00424320, (void*)&M4320);
    cm.mock(0x005BDB80, (void*)&lab::MockU32<0x005BDB80, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x005AE5C0, (void*)&M5AE5C0);
    cm.sites({0x0043FA71, 0x0043FA9B, 0x0043FAC2, 0x0043FACC, 0x0043FAEE, 0x0043FAFC, 0x0043FB1C, 0x0043FB57, 0x0043FB70, 0x0043FB82, 0x0043FB97, 0x0043FBA9, 0x0043FBBD, 0x0043FBE1,
              0x0043FBEF, 0x0043FC0F, 0x0043FC29, 0x0043FC32});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT svt, cvt, gvt;
    svt.set(105, (void*)&N105);
    cvt.set(30, (void*)&lab::MockU32<30, uint32_t, uint32_t>::fn);
    cvt.set(21, (void*)&M21);
    gvt.set(82, (void*)&lab::MockU32<82>::fn);
    gvt.set(83, (void*)&lab::MockU32<83>::fn);
    alignas(16) static uint8_t self[0x40], child[2][0x40], geo[3][0x80], sub[3][0x40];
    for (int k = 0; k < 2; ++k) g_child[k] = child[k];
    for (int k = 0; k < 3; ++k) g_geo[k] = geo[k];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 2; ++k) sc.add(child[k], sizeof child[k]);
    for (int k = 0; k < 3; ++k) { sc.add(geo[k], sizeof geo[k]); sc.add(sub[k], sizeof sub[k]); }
    sys.declare(sc);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        for (int k = 0; k < 2; ++k) { lab::fill(c.rng, child[k], sizeof child[k]); lab::putp(child[k], 0, cvt.slot); if (c.rng.below(3) == 0) lab::put32(child[k], 8, 0); }
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, geo[k], sizeof geo[k]);
            lab::fill(c.rng, sub[k], sizeof sub[k]);
            lab::putp(sub[k], 0, gvt.slot);
            lab::putp(geo[k], 0x54, c.rng.below(3) == 0 ? nullptr : (void*)sub[k]);
            if (c.rng.below(3) == 0) lab::put32(geo[k], 0x3C, lab::get32(geo[k], 0x3C) | 0x800000u);
            else lab::put32(geo[k], 0x3C, lab::get32(geo[k], 0x3C) & ~0x800000u);
        }
        lab::putp(self, 0, svt.slot);
        svt.slot[0] = (void*)cvt.slot;                                   // the this-vtable doubles as a child object (dword 0 -> child vtable, dword 2 = list head)
        svt.slot[2] = (void*)(uintptr_t)(c.rng.below(3) == 0 ? 0u : (1u + c.rng.below(0xFFFF)));
        lab::putp(self, 0, svt.slot);
        const uint32_t seed = c.rng.u32();
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.below(3) == 0 ? 0u : c.rng.u32(), a3 = c.rng.below(3) == 0 ? 0u : c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32(), a7 = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { g_nid = 0; return original(self, a1, a2, a3, a4, a5, a6, a7); },
                  [&] { g_nid = 0; return h2::impl::ZGROUP_vf106(self, nullptr, a1, a2, a3, a4, a5, a6, a7); });
    }
}
