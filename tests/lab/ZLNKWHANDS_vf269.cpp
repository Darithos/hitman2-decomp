// Differential test: ZLNKWHANDS_vf269 (0x00481690) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): the engine object at +0x98 holds, at +0xAD8, a pointer to the "physics"
// mock object (slot 177: 6 stack args, RET 0x18, AL-only bool result: the function returns the dword at M+0x44 when it is non-zero). Stack buffers are compared BY VALUE through the mock logs, never by address:
// this.vf311 -> esi object or null; 0x0046FDA0 (mocked, __thiscall RET 4, AL = 0/1 with junk above; on success writes 3 scripted floats behind its pointer); this.vf34(B) and esi.vf193(B) log the 12 bytes
// behind B and may rewrite them; esi.vf201 -> an object whose +8 points at a block with the 3 position floats at +0x24, or null; esi.vf34(A) logs / rewrites A. The x87 subtraction C = B - A, the scaling by the REAL
// 0x005C1F70 (10000.0f; runs unmocked, incl. its own FCOM branch on |C| == 0) and the REAL 0x005C5CC0 are compared through the slot-177 log (M[0..5] floats, M+0x34, M+0x44, M+0x6C), which then overwrites all 0x70
// bytes (R2) and rewrites M+0x44. Run at FNLAB_PC=24 / 53 / 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf269.cpp"

namespace {
void* g_esi[8];
void* g_obj[8];

void* pick(void* const* a) { return a[lab::g_env.ret.below(8)]; }
uint32_t fbits() {
    lab::Rng& r = lab::g_env.ret;
    if (r.below(4) == 0) return lab::specialF32q(r);
    const float f = r.f(-50.0f, 50.0f);
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
uint32_t __fastcall M311(void* self, void*) { lab::rec(311, self); return (uint32_t)(uintptr_t)pick(g_esi); }
uint32_t __fastcall M201(void* self, void*) { lab::rec(201, self); return (uint32_t)(uintptr_t)pick(g_obj); }
uint32_t __fastcall M46FDA0(void* self, void*, uint32_t* out) {
    lab::rec(0x0046FDA0, self);
    const uint32_t r = lab::ret32();
    if (r & 1u) {
        out[0] = fbits(); out[1] = fbits(); out[2] = fbits();
        return (r & 0xFFFFFF00u) | 1u;
    }
    return r & 0xFFFFFF00u;
}
template <unsigned SLOT> uint32_t __fastcall MVec(void* self, void*, uint32_t* v) {
    lab::rec(SLOT, self, v[0], v[1], v[2]);                            // the 12 bytes behind the pointer, by value
    if (lab::g_env.ret.below(4) != 0) { v[0] = fbits(); v[1] = fbits(); v[2] = fbits(); }
    return lab::ret32();
}
uint32_t __fastcall M177(void* self, void*, uint32_t* m, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(177, self, a1, a2, a3, a4, a5);
    for (int i = 0; i < 6; ++i) lab::g_env.log.push_back(m[i]);
    lab::g_env.log.push_back(m[13]);
    lab::g_env.log.push_back(m[17]);
    lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(m)[0x6C]);
    for (int i = 0; i < 28; ++i) m[i] = lab::ret32();                   // the callee may write the whole 0x70-byte local
    const uint32_t mode = lab::ret32() & 3u;
    if (mode == 0) m[17] = 0;
    return (lab::ret32() & 0xFFFFFF00u) | (mode == 3 ? 0u : (lab::ret32() & 1u));      // AL-only result with junk above
}
}

LAB_TEST(0x00481690, 360, ZLNKWHANDS_vf269) {
    typedef uint32_t(__thiscall * Fn)(void*);                              // plain RET
    const Fn original = (Fn)0x00481690;
    alignas(16) uint8_t self[0x500], esiO[0x40], objO[0x40], inner[0x80], physO[0x40];
    lab::MockVT selfVt, esiVt, physVt;
    selfVt.set(311, (void*)&M311);
    selfVt.set(34, (void*)&MVec<34>);
    esiVt.set(34, (void*)&MVec<35>);                                       // slot 34 of esi, logged under another id
    esiVt.set(193, (void*)&MVec<193>);
    esiVt.set(201, (void*)&M201);
    physVt.set(177, (void*)&M177);
    for (int i = 0; i < 8; ++i) {
        g_esi[i] = i == 0 ? nullptr : (void*)esiO;
        g_obj[i] = i == 1 ? nullptr : (void*)objO;
    }
    lab::CallMocks cm;
    cm.mock(0x0046FDA0, (void*)&M46FDA0);
    cm.sites({0x004816C5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(esiO, sizeof esiO);
    sc.add(objO, sizeof objO);
    sc.add(inner, sizeof inner);
    sc.add(physO, sizeof physO);
    sys.declare(sc);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, esiO, sizeof esiO);
        lab::fill(c.rng, objO, sizeof objO);
        lab::fill(c.rng, inner, sizeof inner);
        lab::fill(c.rng, physO, sizeof physO);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(esiO, 0, esiVt.slot);
        lab::putp(physO, 0, physVt.slot);
        lab::putp(objO, 8, inner);
        lab::putp(sys.engine, 0xAD8, physO);
        for (unsigned k = 0; k < 3; ++k) {
            uint32_t u;
            if (c.rng.below(4) == 0) u = lab::specialF32q(c.rng); else { const float f = c.rng.f(-50.0f, 50.0f); memcpy(&u, &f, 4); }
            lab::put32(inner, 0x24 + 4 * k, u);
        }
        self[0x3C9] = c.rng.below(8) == 0 ? (uint8_t)0 : (uint8_t)(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf269(self, nullptr); });
    }
}
