// Differential test: ZEngineDataBase_InitializeGeoms (0x00420130) against the original code (x87: run at FNLAB_PC=24, 53 and 64).
//   * a1 = REFTAB mock: vf5 (count; NAKED, returns its entry EAX = the vtable pointer half of the time, else a small value), vf18 (begin: writes the 12-byte iterator),
//     vf20 (next: NAKED, logs its entry EAX = &it, writes it[0] = 0 about a third of the time, returns its entry EAX or a random handle). Stack addresses are logged as small ids.
//   * g_pSysInterface via sysif.h; engine (sys+0x98) +0xAD8 = adb mock (vf82 / vf83).
//   * Direct calls mocked: 0x00422CF0 (MockF32: the FSTP float argument is logged, ST0 result popped), 0x00424320 (null / an object whose [0x54] is null or a mock with vf82/vf83),
//     0x00424330 (null / a g object: g[8][0x3C] bit 10 random, vf117), 0x005BBFA0.
//   * Geom list at this+0x5D13: 0..4 nodes (unaligned next pointer at +0x56), flags byte +0x20 random (bits 0, 1, 9 drive the branches).
//   * total = vf5 * 2 + this[0x5D17] small (incl. 0: division by zero, masked) or random. EAX = 0 compared in full; the x87 stack depth is appended to the log.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_InitializeGeoms.cpp"

namespace {
uintptr_t g_ids[8];
int g_nid = 0;
uint8_t* g_obj[3];
uint8_t* g_g[2];
uint32_t norm(uint32_t p) {
    uint32_t spv;
    __asm { mov spv, esp }
    if (p - spv >= 0x4000) return p;
    for (int k = 0; k < g_nid; ++k) if (g_ids[k] == p) return 0x57AC0000u + k;
    if (g_nid < 8) g_ids[g_nid++] = p;
    return 0x57AC0000u + (g_nid - 1);
}
uint32_t fpuTop() {
    unsigned short sw = 0;
    __asm { fnstsw sw }
    return (sw >> 11) & 7;
}
uint32_t __cdecl H5(void* self, uint32_t eaxIn) {
    lab::rec(5u, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : (r >> 1) % 6;
}
uint32_t __cdecl H20(void* self, uint32_t eaxIn, uint8_t* it) {
    lab::rec(20u, self, norm(eaxIn), norm((uint32_t)(uintptr_t)it));
    const uint32_t r = lab::ret32();
    lab::put32(it, 0, (r % 3 == 0) ? 0u : (r | 1u));
    return (r & 8) ? eaxIn : lab::ret32();
}
__declspec(naked) void N5() { __asm { push eax
                                      push ecx
                                      call H5
                                      add  esp, 8
                                      ret } }
__declspec(naked) void N20() { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       call H20
                                       add  esp, 12
                                       ret  4 } }
uint32_t __fastcall M18(void* self, void*, uint8_t* it) {
    lab::rec(18u, self, norm((uint32_t)(uintptr_t)it));
    const uint32_t r = lab::ret32();
    lab::put32(it, 0, (r % 3 == 0) ? 0u : (r | 1u));
    lab::put32(it, 4, lab::ret32());
    lab::put32(it, 8, lab::ret32());
    return lab::ret32();
}
void* __fastcall M424320(void* self, void*, uint32_t h) {
    lab::rec(0x424320u, self, norm(h));
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? nullptr : g_obj[r % 3];
}
void* __fastcall M424330(void* self, void*, uint32_t id) {
    lab::rec(0x424330u, self, id);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? nullptr : g_g[r & 1];
}
} // namespace

LAB_TEST(0x00420130, 687, ZEngineDataBase_InitializeGeoms) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00420130;
    lab::CallMocks cm;
    cm.mock(0x00422CF0, (void*)&lab::MockF32<0x00422CF0, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00424320, (void*)&M424320);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x004201C1, 0x004201D5, 0x0042023D, 0x00420254, 0x004202C8, 0x004202DF, 0x00420380, 0x00420394, 0x004203A8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT rvt, avt, ovt, gvt, nvt;
    rvt.set(5, (void*)&N5);
    rvt.set(18, (void*)&M18);
    rvt.set(20, (void*)&N20);
    avt.set(82, (void*)&lab::MockU32<82>::fn);
    avt.set(83, (void*)&lab::MockU32<83>::fn);
    ovt.set(82, (void*)&lab::MockU32<0x182>::fn);
    ovt.set(83, (void*)&lab::MockU32<0x183>::fn);
    gvt.set(117, (void*)&lab::MockU32<117>::fn);
    nvt.set(20, (void*)&lab::MockU32<0x120, uint32_t, uint32_t, uint32_t>::fn);
    static lab::SysIf sys;
    alignas(16) static uint8_t self[0x5D20], reftab[0x40], adb[0x40], obj[3][0x60], gob[2][0x40], gsub[2][0x40], node[4][0x60];
    for (int k = 0; k < 3; ++k) g_obj[k] = obj[k];
    for (int k = 0; k < 2; ++k) g_g[k] = gob[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reftab, sizeof reftab);
    sc.add(adb, sizeof adb);
    for (auto& b : obj) sc.add(b, sizeof b);
    for (auto& b : gob) sc.add(b, sizeof b);
    for (auto& b : gsub) sc.add(b, sizeof b);
    for (auto& b : node) sc.add(b, sizeof b);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        sys.fill(c.rng);
        memset(self, 0, sizeof self);
        lab::fill(c.rng, self + 0x5D00, 0x20);
        for (int k = 0; k < 32; ++k) lab::put32(self, 4 * c.rng.below(0x5D00 / 4), c.rng.u32());
        lab::fill(c.rng, reftab, sizeof reftab);
        lab::fill(c.rng, adb, sizeof adb);
        lab::putp(reftab, 0, rvt.slot);
        lab::putp(adb, 0, avt.slot);
        lab::putp(sys.engine, 0xAD8, adb);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, obj[k], sizeof obj[k]);
            lab::putp(obj[k], 0, ovt.slot);
            lab::putp(obj[k], 0x54, c.rng.below(3) == 0 ? nullptr : (void*)obj[c.rng.below(3)]);
        }
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, gob[k], sizeof gob[k]);
            lab::fill(c.rng, gsub[k], sizeof gsub[k]);
            lab::putp(gob[k], 0, gvt.slot);
            lab::putp(gob[k], 8, gsub[k]);
        }
        const uint32_t nn = c.rng.below(5);
        lab::putp(self, 0x5D13, nn ? (void*)node[0] : nullptr);
        for (uint32_t k = 0; k < 4; ++k) {
            lab::fill(c.rng, node[k], sizeof node[k]);
            lab::putp(node[k], 0, nvt.slot);
            lab::putp(node[k], 0x56, (k + 1 < nn) ? (void*)node[k + 1] : nullptr);
        }
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0x5D17, 0); break;
            case 1: lab::put32(self, 0x5D17, c.rng.below(20)); break;
            case 2: lab::put32(self, 0x5D17, (uint32_t)-(int32_t)c.rng.below(20)); break;
            default: break;
        }
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { g_nid = 0; const uint32_t r = original(self, reftab); lab::rec(0xF0F0u, nullptr, fpuTop()); return r; },
                  [&] { g_nid = 0; const uint32_t r = h2::impl::ZEngineDataBase_InitializeGeoms(self, nullptr, reftab); lab::rec(0xF0F0u, nullptr, fpuTop()); return r; });
    }
}
