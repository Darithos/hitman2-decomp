// Differential test: ZLNKWHANDS_vf268 (0x00481510) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): the engine object at +0x98 holds, at +0xAD8, a pointer to the "physics"
// mock object (slot 177: 6 stack args, RET 0x18). The ENTRY EAX is random (lab::EaxThunk / `entryEax`): the this+0x3C9 == 0 exit returns it with AL cleared.
// Mocks (stack buffers are compared BY VALUE, never by address): this.vf311 -> esi object or null; esi.vf201 -> ebp object (its +8 points at a block with the 3 position floats at +0x24) or null;
// esi.vf34(P) / edi.vf34(Q): log the 12 bytes behind the pointer (the copy of the source floats resp. zeros) then overwrite them with scripted floats (or leave them: 1 in 4);
// 0x0046FDD0 (first call random, second call = whatever the slot-177 mock decided, equal to M+0x44 / differing in AL only / differing above AL / random); 0x00424330 -> edi object or null;
// slot 177 logs M[0..5] floats and M+0x34 / M+0x44 / M+0x6C (set by the REAL 0x005C5CC0, which runs unmocked), then overwrites all 0x70 bytes (R2). The x87 subtraction is compared bit for bit through those logs;
// run at FNLAB_PC=24 / 53 / 64.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf268.cpp"

namespace {
uint32_t g_n = 0, g_second = 0;
void* g_esi[8];
void* g_ebp[8];
void* g_edi[8];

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
uint32_t __fastcall M201(void* self, void*) { lab::rec(201, self); return (uint32_t)(uintptr_t)pick(g_ebp); }
uint32_t __fastcall M424330(void* self, void*, uint32_t a) { lab::rec(0x00424330, self, a); return (uint32_t)(uintptr_t)pick(g_edi); }
uint32_t __fastcall M46FDD0(void* self, void*) {
    lab::rec(0x0046FDD0, self);
    const uint32_t r = lab::ret32();
    return (g_n++ == 0) ? r : g_second;
}
uint32_t __fastcall M34(void* self, void*, uint32_t* v) {
    lab::rec(34, self, v[0], v[1], v[2]);                              // the 12 bytes behind the pointer, by value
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
    const uint32_t x = m[17];
    g_second = mode == 0 ? x : mode == 1 ? (x ^ 1u) : mode == 2 ? (x ^ 0x100u) : lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x00481510, 376, ZLNKWHANDS_vf268) {
    typedef uint32_t(__thiscall * Fn)(void*);                              // plain RET
    lab::EaxThunk th(0x00481510);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x500], esiO[0x40], ebpO[0x40], inner[0x80], ediO[0x40], physO[0x40];
    lab::MockVT selfVt, esiVt, ediVt, physVt;
    selfVt.set(311, (void*)&M311);
    esiVt.set(201, (void*)&M201);
    esiVt.set(34, (void*)&M34);
    ediVt.set(34, (void*)&M34);
    physVt.set(177, (void*)&M177);
    for (int i = 0; i < 8; ++i) {
        g_esi[i] = i == 0 ? nullptr : (void*)esiO;
        g_ebp[i] = i == 1 ? nullptr : (void*)ebpO;
        g_edi[i] = i == 2 ? nullptr : (void*)ediO;
    }
    lab::CallMocks cm;
    cm.mock(0x0046FDD0, (void*)&M46FDD0);
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x00481558, 0x00481569, 0x0048165E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(esiO, sizeof esiO);
    sc.add(ebpO, sizeof ebpO);
    sc.add(inner, sizeof inner);
    sc.add(ediO, sizeof ediO);
    sc.add(physO, sizeof physO);
    sys.declare(sc);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, esiO, sizeof esiO);
        lab::fill(c.rng, ebpO, sizeof ebpO);
        lab::fill(c.rng, inner, sizeof inner);
        lab::fill(c.rng, ediO, sizeof ediO);
        lab::fill(c.rng, physO, sizeof physO);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(esiO, 0, esiVt.slot);
        lab::putp(ediO, 0, ediVt.slot);
        lab::putp(physO, 0, physVt.slot);
        lab::putp(ebpO, 8, inner);
        lab::putp(sys.engine, 0xAD8, physO);
        for (unsigned k = 0; k < 3; ++k) lab::put32(inner, 0x24 + 4 * k, c.rng.below(4) == 0 ? lab::specialF32q(c.rng) : [&] { const float f = c.rng.f(-50.0f, 50.0f); uint32_t u; memcpy(&u, &f, 4); return u; }());
        self[0x3C9] = c.rng.below(8) == 0 ? (uint8_t)0 : (uint8_t)(1 + c.rng.below(255));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; g_second = 0; return original(self); },
                  [&] { g_n = 0; g_second = 0; return h2::impl::ZLNKWHANDS_vf268(self, k); });
    }
}
