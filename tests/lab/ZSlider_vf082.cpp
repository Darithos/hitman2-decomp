// Differential test: ZSlider_vf082 (0x004C3120) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h). Everything the function calls is mocked:
//   direct: 0x004BF0B0 (base init: the first call of every run, resets the per-run scripts), 0x00429240 / 0x004347F0 (list tests: 0 for a null node, else non-zero for a scripted number of calls,
//   a full-EAX 0 / non-zero), 0x005BB070 (next node or null), 0x00424310 / 0x00424330 (engine handle / object lookups), 0x005BCC30 / 0x005BCC70 (vec3 getters: write 12 bytes through the pointer
//   they receive; the pointer is a frame pointer in the function's own 0x1C-byte frame: logged as an OFFSET from the base learned at the first call (V = base + 0x10), never as an address),
//   0x004BE970 (ctor on the call's stack argument slot: the mock writes the dword into it, half of the time NOT the argument but a random value, so that the function must pass the slot value, and logs only the argument),
//   virtual: this slots 170 (returns the object whose slot 204 gets the 5-argument message), 207 (naked pass-through, 1 arg) and 209 (naked pass-through, 2 args: returns its entry EAX unchanged,
//   or that EAX with a new low byte, or a random value: only right when the reimplementation preloads EAX with the slot-207 result like the original), the child objects' slots 115 (AL random), 29
//   (&V: the mock logs the bits of V) and 142 (&W, 0: logs W.x / W.y, and W.z only when the original wrote it, i.e. when the 5BCC30(&W) call happened: W.z is an uninitialised stack dword otherwise).
// Floats: ordinary values three times out of four, special values otherwise; the thumb offset field [this+0xB8] is exactly 0.0f (or -0.0f) a third of the time (the `==` path). Run also at
// FNLAB_PC=24 / 53 / 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSlider_vf082.cpp"

namespace {
uint8_t* g_base = nullptr;
bool g_wz = false;
int g_c1 = 0, g_c2 = 0;
bool g_special = false;
alignas(16) uint8_t g_n1[4][0x80], g_n2[4][0x80], g_obj[3][0x40], g_sub[4][0x20], g_x2[2][0x20], g_esi2[0x20];

uint32_t off(const void* p) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    if (g_base && b >= g_base && b < g_base + 0x1C) return 0xF0000000u | (uint32_t)(b - g_base);
    return (uint32_t)(uintptr_t)p;
}
float rf() {
    if (g_special && (lab::g_env.ret.u32() & 3) == 0) { const uint32_t b = lab::specialF32q(lab::g_env.ret); float f; memcpy(&f, &b, 4); return f; }
    return lab::g_env.ret.f(-100.0f, 100.0f);
}
void putf(void* p, size_t o, float f) { memcpy(static_cast<uint8_t*>(p) + o, &f, 4); }
uint32_t __fastcall M4BF0B0(void* self, void*) {
    lab::rec(0x004BF0B0u, self);
    g_base = nullptr;
    g_wz = false;
    g_c1 = (int)(lab::ret32() % 4);
    g_c2 = (int)(lab::ret32() % 4);
    return lab::ret32();
}
uint32_t __fastcall M429240(void* ecx, void*) {
    lab::rec(0x00429240u, ecx);
    const uint32_t r = lab::ret32();
    if (!ecx) return 0u;
    if (g_c1 > 0) { --g_c1; return r | 1u; }
    return 0u;
}
uint32_t __fastcall M4347F0(void* ecx, void*) {
    lab::rec(0x004347F0u, ecx);
    const uint32_t r = lab::ret32();
    if (!ecx) return 0u;
    if (g_c2 > 0) { --g_c2; return r | 1u; }
    return 0u;
}
uint32_t __fastcall M5BB070(void* ecx, void*) {
    lab::rec(0x005BB070u, ecx);
    const uint32_t r = lab::ret32();
    return (r % 8) == 0 ? 0u : (uint32_t)(uintptr_t)g_n2[(r >> 4) % 4];
}
uint32_t __fastcall M424310(void* ecx, void*, uint32_t a) {
    lab::rec(0x00424310u, ecx, a);
    return lab::ret32();
}
uint32_t __fastcall M424330(void* ecx, void*, uint32_t a) {
    lab::rec(0x00424330u, ecx, a);
    return (uint32_t)(uintptr_t)g_x2[lab::ret32() % 2];
}
uint32_t __fastcall M5BCC30(void* ecx, void*, void* pv) {
    if (!g_base) g_base = static_cast<uint8_t*>(pv) - 0x10;
    lab::rec(0x005BCC30u, ecx, off(pv));
    if (pv == g_base + 4) g_wz = true;
    for (int k = 0; k < 3; ++k) putf(pv, 4 * k, rf());
    return lab::ret32();
}
uint32_t __fastcall M5BCC70(void* ecx, void*, void* pv) {
    lab::rec(0x005BCC70u, ecx, off(pv));
    for (int k = 0; k < 3; ++k) putf(pv, 4 * k, rf());
    return lab::ret32();
}
uint32_t __fastcall M4BE970(void* slot, void*, uint32_t a) {
    lab::rec(0x004BE970u, nullptr, a);
    const uint32_t r = lab::ret32();
    lab::put32(slot, 0, (r & 1) ? a : lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M170(void* self, void*) {
    lab::rec(170u, self);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_esi2;
}
uint32_t __fastcall M115(void* self, void*, uint32_t a) {
    lab::rec(115u, self, a);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __fastcall M29(void* self, void*, void* pv) {
    lab::rec(29u, self, off(pv), lab::get32(pv, 0), lab::get32(pv, 4), lab::get32(pv, 8));
    return lab::ret32();
}
uint32_t __fastcall M142(void* self, void*, void* pw, uint32_t z) {
    lab::rec(142u, self, off(pw), z, lab::get32(pw, 0), lab::get32(pw, 4), g_wz ? lab::get32(pw, 8) : 0u);
    return lab::ret32();
}
// slot 207 (1 arg): a plain mock with a full random result (the real ZSlider_vf207 writes all of EAX: `mov eax,[esp+4]` ...); slot 209 (2 args, RET 8): a NAKED pass-through mock
uint32_t __fastcall M207(void* self, void*, uint32_t a) {
    lab::rec(207u, self, a);
    return lab::ret32();
}
uint32_t __cdecl H209(uint32_t e, void* c, uint32_t a, uint32_t b) {
    lab::rec(209u, c, e, a, b);
    const uint32_t r = lab::ret32();
    switch (r % 3) { case 0: return e; case 1: return (e & 0xFFFFFF00u) | (r >> 8 & 0xFFu); default: return lab::ret32(); }
}
__declspec(naked) void M209() { __asm push dword ptr [esp + 8] __asm push dword ptr [esp + 8] __asm push ecx __asm push eax __asm call H209 __asm add esp, 16 __asm ret 8 }
} // namespace

LAB_TEST(0x004C3120, 522, ZSlider_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C3120;
    lab::CallMocks cm;
    cm.mock(0x004BF0B0, (void*)&M4BF0B0);
    cm.mock(0x00429240, (void*)&M429240);
    cm.mock(0x004347F0, (void*)&M4347F0);
    cm.mock(0x005BB070, (void*)&M5BB070);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005BCC30, (void*)&M5BCC30);
    cm.mock(0x005BCC70, (void*)&M5BCC70);
    cm.mock(0x004BE970, (void*)&M4BE970);
    cm.sites({0x004C3132, 0x004C313C, 0x004C3160, 0x004C3178, 0x004C31A3, 0x004C31BA, 0x004C31EC, 0x004C31F5, 0x004C320F, 0x004C3222, 0x004C3246, 0x004C3253, 0x004C328D, 0x004C32E5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT thisVt, objVt, esiVt;
    thisVt.set(170, (void*)&M170);
    thisVt.set(207, (void*)&M207);
    thisVt.set(209, (void*)&M209);
    objVt.set(115, (void*)&M115);
    objVt.set(29, (void*)&M29);
    objVt.set(142, (void*)&M142);
    esiVt.set(204, (void*)&lab::MockU32<204, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) static uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : g_n1) sc.add(n, sizeof n);
    for (auto& n : g_n2) sc.add(n, sizeof n);
    for (auto& o : g_obj) sc.add(o, sizeof o);
    for (auto& s : g_sub) sc.add(s, sizeof s);
    for (auto& x : g_x2) sc.add(x, sizeof x);
    sc.add(g_esi2, sizeof g_esi2);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : g_n1) lab::fill(c.rng, n, sizeof n);
        for (auto& n : g_n2) lab::fill(c.rng, n, sizeof n);
        for (auto& o : g_obj) lab::fill(c.rng, o, sizeof o);
        for (auto& s : g_sub) lab::fill(c.rng, s, sizeof s);
        for (auto& x : g_x2) lab::fill(c.rng, x, sizeof x);
        lab::fill(c.rng, g_esi2, sizeof g_esi2);
        sys.fill(c.rng);
        g_special = c.rng.below(4) == 0;
        lab::putp(self, 0, thisVt.slot);
        lab::putp(g_esi2, 0, esiVt.slot);
        for (int k = 0; k < 3; ++k) {
            lab::putp(g_obj[k], 0, objVt.slot);
            lab::putp(g_obj[k], 8, g_sub[k]);
            lab::put32(g_obj[k], 0x24, c.rng.below(3) == 0 ? 0x80u : c.rng.u32());
        }
        for (int k = 0; k < 2; ++k) lab::putp(g_x2[k], 8, g_sub[3]);
        for (int k = 0; k < 4; ++k) {
            lab::putp(g_n1[k], 0x54, g_obj[c.rng.below(3)]);
            lab::putp(g_n1[k], 0x60, k < 3 ? (void*)g_n1[k + 1] : nullptr);
            lab::putp(g_n2[k], 0x54, c.rng.below(4) == 0 ? nullptr : (void*)g_obj[c.rng.below(3)]);
        }
        lab::putp(self, 0x50, c.rng.below(8) == 0 ? nullptr : (void*)g_n1[0]);
        lab::putp(self, 0x54, c.rng.below(8) == 0 ? nullptr : (void*)g_n2[c.rng.below(4)]);
        if (c.rng.below(4) == 0) lab::put32(self, 0xC0, 0u);
        switch (c.rng.below(3)) { case 0: lab::put32(self, 0xB8, 0u); break; case 1: lab::put32(self, 0xB8, 0x80000000u); break; default: break; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSlider_vf082(self, nullptr); });
    }
}
