// Differential test: ZEngineDataBase_LoadMsgs (0x00420BC0) against the original code (x87 running average: run at FNLAB_PC=24, 53 and 64).
//   * The loop always runs 0x402 times: 0x0042BFA0 (read one string) is a cheap NAKED mock that hands out a per-case table of string pointers (mostly null; 0, 1/256, 1/64 or 1/32
//     non-null) and counts its calls and wrong ECX values (logged after the run). Everything else is logged per call.
//   * The hash table object m: 0x004DFA10 (alloc) returns m (or null: then all strings are null), then the two arrays; the ctor mock 0x005C16E0 sets m[4]/m[0x18] to the arrays and
//     m[8] / m[0xC] (equal: no reallocation, only drivable with 0 == 0 and no strings because the original has just stored m[0x18] = 0; m[8] == 0 or != 0: the two frees). Capacities 4..64 (a power of two), bit array dense or random, so probing, the "probes > n" grow branch
//     and the found branch all run.
//   * m's virtual slots come from the REAL vtable 0x0063F4C0 that the original stores: its slots 4 (0x00425090) and 5 (0x00424BE0) are patched in the lab's image copy for the
//     duration of the test (restored at the end). vf5's result has junk in bits 8..31 (only AL is tested).
//   * 0x004140C0 gets the VALUE of g_pSysInterface as ECX (logged) and returns consecutive blocks of a destination pool (the strcpy result is compared in the post-state).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_LoadMsgs.cpp"

namespace {
uint32_t g_tab[0x410];
uint32_t g_idx = 0, g_badEcx = 0, g_a1 = 0;
uintptr_t g_ids[16];
int g_nid = 0;
uint8_t *g_m, *g_arrA, *g_arrB, *g_dst;
uint32_t g_allocN = 0, g_dstOff = 0, g_nullM = 0, g_e8 = 0, g_ec = 0;
uint32_t norm(uint32_t p) {
    uint32_t spv;
    __asm { mov spv, esp }
    if (p - spv >= 0x8000) return p;
    for (int k = 0; k < g_nid; ++k) if (g_ids[k] == p) return 0x57AC0000u + k;
    if (g_nid < 16) g_ids[g_nid++] = p;
    return 0x57AC0000u + (g_nid - 1);
}
__declspec(naked) void M42BFA0() {
    __asm {
        mov  eax, g_idx
        inc  dword ptr g_idx
        mov  edx, dword ptr g_tab[eax * 4]
        cmp  ecx, g_a1
        je   ok
        inc  dword ptr g_badEcx
    ok:
        mov  ecx, [esp + 4]
        mov  [ecx], edx
        mov  eax, edx
        ret  4
    }
}
void* __cdecl MAlloc(uint32_t size) {
    lab::rec(0x4DFA10u, nullptr, size);
    const uint32_t n = g_allocN++;
    if (n == 0) return g_nullM ? nullptr : g_m;
    return n == 1 ? g_arrA : g_arrB;
}
uint32_t __fastcall M5C16E0(uint8_t* m, void*, uint32_t cap) {
    lab::rec(0x5C16E0u, m, cap);
    lab::put32(m, 4, (uint32_t)(uintptr_t)g_arrB);
    lab::put32(m, 0x18, (uint32_t)(uintptr_t)g_arrA);
    lab::put32(m, 8, g_e8);
    lab::put32(m, 0xC, g_ec);
    lab::put32(m, 0x10, lab::ret32());
    lab::put32(m, 0x14, lab::ret32());
    return (uint32_t)(uintptr_t)m;
}
uint32_t __cdecl MFree(uint32_t p) { lab::rec(0x4029D0u, nullptr, p); return lab::ret32(); }
uint32_t __fastcall M4140C0(void* self, void*, uint32_t len) {
    lab::rec(0x4140C0u, self, len);
    uint8_t* const r = g_dst + g_dstOff;
    g_dstOff = (g_dstOff + len + 3) & 0xFFCu;
    return (uint32_t)(uintptr_t)r;
}
uint32_t __fastcall M5C17E0(void* self, void*) { lab::rec(0x5C17E0u, self); return lab::ret32(); }
uint32_t __fastcall MVf4(void* self, void*, uint32_t p, uint32_t* k, uint32_t* st) {
    lab::rec(0x425090u, self, p, norm((uint32_t)(uintptr_t)k), norm((uint32_t)(uintptr_t)st));
    *k = lab::ret32();
    *st = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M5C17F0(void* self, void*, uint32_t k) { lab::rec(0x5C17F0u, self, k); return lab::ret32() & 63u; }
uint32_t __fastcall M5C1820(void* self, void*, uint32_t st) { lab::rec(0x5C1820u, self, st); return lab::ret32() | 1u; }
uint32_t __fastcall MVf5(void* self, void*, uint32_t slot, uint32_t p) {
    lab::rec(0x424BE0u, self, slot, p);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? (r | 0x10u) : (r & 0xFFFFFF00u);
}
void PatchSlot(uint32_t at, uint32_t v) {
    DWORD old;
    VirtualProtect((void*)(uintptr_t)at, 4, PAGE_READWRITE, &old);
    *(volatile uint32_t*)(uintptr_t)at = v;
    VirtualProtect((void*)(uintptr_t)at, 4, old, &old);
}
} // namespace

LAB_TEST(0x00420BC0, 727, ZEngineDataBase_LoadMsgs) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00420BC0;
    lab::CallMocks cm;
    cm.mock(0x00420B20, (void*)&lab::MockU32<0x00420B20>::fn);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005C16E0, (void*)&M5C16E0);
    cm.mock(0x004029D0, (void*)&MFree);
    cm.mock(0x0042BFA0, (void*)&M42BFA0);
    cm.mock(0x004140C0, (void*)&M4140C0);
    cm.mock(0x005C17E0, (void*)&M5C17E0);
    cm.mock(0x005C17F0, (void*)&M5C17F0);
    cm.mock(0x005C1820, (void*)&M5C1820);
    cm.mock(0x00424F30, (void*)&lab::MockU32<0x00424F30, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00420BF2, 0x00420BF9, 0x00420C1C, 0x00420C3F, 0x00420C48, 0x00420C57, 0x00420C69, 0x00420CE8, 0x00420D09, 0x00420D34, 0x00420D52, 0x00420D60,
              0x00420DAC, 0x00420DBF, 0x00420E5B});
    if (!cm.ok()) c.fail("call mock setup failed");
    const uint32_t old4 = *(const uint32_t*)0x0063F4D0, old5 = *(const uint32_t*)0x0063F4D4;
    if (old4 != 0x00425090u || old5 != 0x00424BE0u) c.fail("vtable 0x63F4C0 slots 4/5 not as expected");
    PatchSlot(0x0063F4D0, (uint32_t)(uintptr_t)&MVf4);
    PatchSlot(0x0063F4D4, (uint32_t)(uintptr_t)&MVf5);
    static lab::MockVT avt;
    avt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    static lab::SysIf sys;
    alignas(16) static uint8_t self[0x1C60], a1[0x40], m[0x40], arrA[0x200], arrB[0x10], strs[0x200], dst[0x4000];
    g_m = m; g_arrA = arrA; g_arrB = arrB; g_dst = dst;
    g_a1 = (uint32_t)(uintptr_t)a1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(m, sizeof m);
    sc.add(arrA, sizeof arrA);
    sc.add(arrB, sizeof arrB);
    sc.add(strs, sizeof strs);
    sc.add(dst, sizeof dst);
    sys.declare(sc);
    static const uint32_t kRate[] = {0, 256, 64, 32};
    for (int i = 0; i < 200; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::putp(a1, 0, avt.slot);
        lab::fill(c.rng, m, sizeof m);
        lab::fill(c.rng, arrA, sizeof arrA);
        lab::fill(c.rng, arrB, sizeof arrB);
        if (c.rng.below(3) == 0) memset(arrB, 0xFF, sizeof arrB);
        memset(dst, 0, sizeof dst);
        for (size_t j = 0; j < sizeof strs; ++j) { const uint32_t r = c.rng.u32(); strs[j] = (r % 7 == 0) ? 0 : (uint8_t)('a' + r % 26); }
        strs[sizeof strs - 1] = 0;
        g_nullM = c.rng.below(8) == 0;
        const uint32_t mode = c.rng.below(3);       // 0: m[8] == m[0xC] == 0 (the original stores m[0x18] = 0 first: a non-zero equal capacity would zero memory at address 0)
        const uint32_t rate = (g_nullM || mode == 0) ? 0 : kRate[c.rng.below(4)];
        for (uint32_t j = 0; j < 0x402; ++j) g_tab[j] = (rate && c.rng.below(rate) == 0) ? (uint32_t)(uintptr_t)(strs + c.rng.below(0x1F0)) : 0u;
        g_ec = 4u << c.rng.below(5);
        switch (mode) {
            case 0: g_ec = 0; g_e8 = 0; break;
            case 1: g_e8 = 0; break;
            default: g_e8 = g_ec << 1; break;
        }
        const uint32_t seed = c.rng.u32();
        auto pre = [&] { g_idx = 0; g_badEcx = 0; g_allocN = 0; g_dstOff = 0; g_nid = 0; };
        lab::Both(c, sc, seed,
                  [&] { pre(); const uint32_t r = original(self, a1); lab::rec(0x42BFA0u, nullptr, g_idx, g_badEcx); return r; },
                  [&] { pre(); const uint32_t r = h2::impl::ZEngineDataBase_LoadMsgs(self, nullptr, a1); lab::rec(0x42BFA0u, nullptr, g_idx, g_badEcx); return r; });
    }
    PatchSlot(0x0063F4D0, old4);
    PatchSlot(0x0063F4D4, old5);
}
