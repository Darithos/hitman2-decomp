// Differential test: ZGROUP_vf000 (0x004409E0, plain RET, x87: bounding boxes / sphere of a group from its children) against the original code. Run at FNLAB_PC=24, 53 and 64.
//   * this's slot 9 (+0x24): NAKED pass-through, logs ECX and its entry EAX (= the vtable pointer); returns 0, a random value or its entry EAX (a missing EAX preload fails);
//   * 0x005BBCA0 (thiscall, no args): AL = 0/1 with junk above; 0x005BDED0: returns a name: exactly "MOVETOCREATION", a copy differing at one of the 15 compared bytes, or a random short one;
//   * 0x005BB540 (thiscall RET 8: D, C): writes scripted floats into both 12-byte stack buffers (logged by value afterwards), AL = 0/1 with junk;
//   * 0x005C25D0 / 0x005C2610 (ECX = destination, EDX = source, plain RET): log the destination and source CONTENTS (both stack locals) and write the destination: the source, the +-1e38
//     sentinel, or random floats (drives both sentinel compares both ways);
//   * 0x005BBCE0 (RET 12), 0x005BA9B0 / 0x005BBD00 (RET 4: log the 12 bytes behind the pointer), 0x005BBCC0 (RET 4: logs the float argument; returns a random full EAX: it reaches EAX);
//   * 0x005C1EF0 (RET 4): NAKED pass-through, logs whether ECX is this+0x24 (else the stack local C) and the vector contents, writes scripted floats, returns its ENTRY EAX half of the time
//     (= &lo2 in the original on the last call: a stack address, normalised to a marker in both runs).
//   * the .data literal 0x00685160 ("MOVETOCREATION", 15 bytes) is a declared global: its real bytes 7/8 of the time, random otherwise.
//   Children: 0..5 links (+0x60 next). byte [this+0x14] bit 0 random. FNCLEX before both runs (the status word reaches EAX on one path). Compared: full EAX, the log, all blocks.
#include <intrin.h>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf000.cpp"

namespace {
alignas(16) uint8_t g_self[0x80];
alignas(16) uint8_t g_geo[0x40];
alignas(16) uint8_t g_links[5][0x70];
alignas(16) char g_names[4][24];
lab::MockVT g_vt;

void ClearFpu() {
    __asm { fnclex }
}
uint32_t NormEax(uint32_t r) {
    const uint32_t sp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_AddressOfReturnAddress()));
    const int hs = static_cast<int>(sp >> 16), hr = static_cast<int>(r >> 16);
    if (hr >= hs - 1 && hr <= hs + 1) return 0xAAAAAAAAu;
    return r;
}
uint32_t scriptF() {
    const uint32_t r = lab::ret32();
    if (r % 10 == 0) return lab::specialF32q(lab::g_env.ret);
    float f = lab::g_env.ret.f(-100.0f, 100.0f);
    uint32_t b;
    memcpy(&b, &f, 4);
    return b;
}
void logVec(const void* p) { for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(lab::get32(p, 4 * i)); }

uint32_t __cdecl H9(void* self, uint32_t eaxIn) {
    lab::rec(9, self, eaxIn);
    const uint32_t r = lab::ret32() % 3;
    return r == 0 ? 0u : (r == 1 ? eaxIn : (lab::ret32() | 1u));
}
__declspec(naked) void M9() {
    __asm {
        push eax
        push ecx
        call H9
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M5BBCA0(void* link, void*) {
    lab::rec(0x005BBCA0u, link);
    return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() % 4 == 0 ? 1u : 0u);
}
uint32_t __fastcall M5BDED0(void* link, void*) {
    lab::rec(0x005BDED0u, link);
    return (uint32_t)(uintptr_t)g_names[lab::ret32() % 4];
}
uint32_t __fastcall M5BB540(void* link, void*, uint32_t* D, uint32_t* C) {
    lab::rec(0x005BB540u, link);
    for (int i = 0; i < 3; ++i) { D[i] = scriptF(); C[i] = scriptF(); }
    return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() % 5 != 0 ? 1u : 0u);
}
template <uint32_t ADDR> void __fastcall MMinMax(uint32_t* dst, const uint32_t* src) {
    lab::rec(ADDR, nullptr);
    logVec(dst);
    logVec(src);
    const uint32_t m = lab::ret32() % 4;
    for (int i = 0; i < 3; ++i) dst[i] = m == 0 ? src[i] : (m == 1 ? (ADDR == 0x005C25D0u ? 0xFE967699u : 0x7E967699u) : (m == 2 ? scriptF() : dst[i]));
}
uint32_t __fastcall M5BBCE0(void* g, void*, uint32_t a, uint32_t b, uint32_t c3) { lab::rec(0x005BBCE0u, g, a, b, c3); return lab::ret32(); }
uint32_t __fastcall M5BA9B0(void* g, void*, const uint32_t* p) { lab::rec(0x005BA9B0u, g); logVec(p); return lab::ret32(); }
uint32_t __fastcall M5BBD00(void* g, void*, const uint32_t* p) { lab::rec(0x005BBD00u, g); logVec(p); return lab::ret32(); }
uint32_t __fastcall M5BBCC0(void* g, void*, uint32_t r) { lab::rec(0x005BBCC0u, g, r); return lab::ret32(); }
uint32_t __cdecl H5C1EF0(uint32_t* v, uint32_t f, uint32_t eaxIn) {
    lab::rec(0x005C1EF0u, nullptr, v == (uint32_t*)(g_self + 0x24) ? 1u : 0u, f);
    logVec(v);
    for (int i = 0; i < 3; ++i) v[i] = scriptF();
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M5C1EF0() {       // __thiscall, RET 4
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H5C1EF0
        add  esp, 12
        ret  4
    }
}
void makeNames(lab::Rng& r) {
    static const char kLit[] = "MOVETOCREATION";
    for (int n = 0; n < 4; ++n) {
        char* s = g_names[n];
        for (int k = 0; k < 24; ++k) s[k] = (char)('A' + r.below(26));
        const uint32_t m = r.below(4);
        if (m <= 1) memcpy(s, kLit, 15);                                         // exact (with its NUL)
        if (m == 1) { const uint32_t p = r.below(15); s[p] = (p == 14) ? 'X' : (char)(s[p] ^ 0x20); }   // one byte differs (incl. the NUL position)
        if (m == 2) s[r.below(10)] = 0;                                          // random short name
        if (m == 3) { memcpy(s, kLit, 15); s[r.below(14)] = 0; }                 // a prefix of the literal
        s[23] = 0;
    }
}
} // namespace

LAB_TEST(0x004409E0, 921, ZGROUP_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004409E0;
    lab::CallMocks cm;
    cm.mock(0x005BBCA0, (void*)&M5BBCA0);
    cm.mock(0x005BDED0, (void*)&M5BDED0);
    cm.mock(0x005BB540, (void*)&M5BB540);
    cm.mock(0x005C25D0, (void*)&MMinMax<0x005C25D0u>);
    cm.mock(0x005C2610, (void*)&MMinMax<0x005C2610u>);
    cm.mock(0x005BBCE0, (void*)&M5BBCE0);
    cm.mock(0x005BA9B0, (void*)&M5BA9B0);
    cm.mock(0x005BBD00, (void*)&M5BBD00);
    cm.mock(0x005BBCC0, (void*)&M5BBCC0);
    cm.mock(0x005C1EF0, (void*)&M5C1EF0);
    cm.sites({0x00440AA2, 0x00440AB6, 0x00440AD8, 0x00440B69, 0x00440B76, 0x00440B83, 0x00440B90, 0x00440BC2, 0x00440BE7, 0x00440C39, 0x00440C46, 0x00440C91, 0x00440CC1, 0x00440D34});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vt.set(9, (void*)&M9);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_geo, sizeof g_geo);
    for (auto& l : g_links) sc.add(l, sizeof l);
    sc.add(g_names, sizeof g_names);
    sc.global(0x00685160, 15);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_geo, sizeof g_geo);
        for (auto& l : g_links) lab::fill(c.rng, l, sizeof l);
        makeNames(c.rng);
        sc.randomizeGlobals(c.rng);
        if (c.rng.below(8) != 0) { static const char kLit[15] = {'M', 'O', 'V', 'E', 'T', 'O', 'C', 'R', 'E', 'A', 'T', 'I', 'O', 'N', 0}; for (int k = 0; k < 15; ++k) sc.setG<uint8_t>(0x00685160 + k, (uint8_t)kLit[k]); }
        lab::putp(g_self, 0, g_vt.slot);
        lab::putp(g_self, 8, g_geo);
        const int nl = (int)c.rng.below(6);
        for (int k = 0; k < 5; ++k) lab::putp(g_links[k], 0x60, k + 1 < nl ? (void*)g_links[k + 1] : nullptr);
        lab::putp(g_self, 0x50, nl > 0 ? (void*)g_links[0] : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { ClearFpu(); return NormEax(original(g_self)); }, [&] { ClearFpu(); return NormEax(h2::impl::ZGROUP_vf000(g_self, nullptr)); });
    }
}
