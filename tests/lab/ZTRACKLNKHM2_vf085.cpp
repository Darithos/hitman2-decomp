// Differential test: ZTRACKLNKHM2_vf085 (0x00509BC0) against the original code; the original is called through lab::EaxThunk (the first exit returns the caller's EAX).
// Mocks: 0x00424330 (geometry objects or null; never null right after the scene COM was asked for 0x00684EB4 -- the original does not check that one), geometry vf221 / vf34 / vf344,
// 0x00422270 (scene COM, vf34 writes the out value and remembers the name), this->vf34 / 203 / 303 / 304 / 311 / 337 / 407 / 414, the object o returned by vf311 and its x
// (NAKED mocks for o.vf203, x.vf193, o.vf206, o.vf204: they log their entry EAX and sometimes return it, fully or only AL replaced), E.vf177 (naked, logs the entry EAX),
// 0x00613980 (writes W), the fastcall distance 0x005C1E00 (float in ST0, equal values and NaN included), 0x00613950 (naked, EAX pass-through), 0x00613840, 0x005C5CC0 (fills the
// 0x70-byte ray), 0x0044DEC0, 0x00464B20. Stack buffers are logged as a marker + hash of their bytes.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf085.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }
uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }

alignas(16) uint8_t g_self[0x800];
alignas(16) uint8_t g_geo[0x10];
alignas(16) uint8_t g_com[0x10];
alignas(16) uint8_t g_o[0x10];
alignas(16) uint8_t g_x[0x10];
alignas(16) uint8_t g_E[0x10];
lab::SysIf g_sys;
uint32_t g_lastName = 0;
uint32_t g_dist = 0;

uint32_t __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    if (g_lastName != 0x00684EB4u && (r & 3) == 0) return 0u;
    return lab::u32Of(g_geo);
}
uint32_t __fastcall MCom34(void* self, void*, uint32_t name, void* out) {
    lab::rec(0x34C, self, name);
    logObj(out, 4);
    g_lastName = name;
    lab::put32(out, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MG221(void* self, void*, uint32_t idx, void* v) {
    lab::rec(221, self, idx);
    logObj(v, 0);
    for (int k = 0; k < 3; ++k) lab::put32(v, 4 * k, fbits(((int32_t)(lab::ret32() % 2001) - 1000) / 10.0f));
    return lab::ret32();
}
uint32_t __fastcall MV34(void* self, void*, void* v) {           // geometry vf34 and this->vf34: transform / fill a vector in place
    lab::rec(34, self);
    logObj(v, 12);
    for (int k = 0; k < 3; ++k) lab::put32(v, 4 * k, fbits(((int32_t)(lab::ret32() % 2001) - 1000) / 10.0f));
    return lab::ret32();
}
uint32_t __fastcall M311(void* self, void*) {
    lab::rec(311, self);
    return (lab::ret32() & 3) == 0 ? 0u : lab::u32Of(g_o);
}
// o / x methods: naked, entry EAX visible
uint32_t __cdecl HO(uint32_t slot, void* ecxv, uint32_t eaxIn) {
    lab::rec(slot, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    switch (slot) {
    case 203: return (r & 1) ? eaxIn : lab::u32Of(g_x);                        // x (EAX untouched: x = o)
    case 193: return (r & 2) ? ((eaxIn & 0xFFFFFF00u) | (r & 1)) : ((lab::ret32() & 0xFFFFFF00u) | (r & 1));
    case 206: return (r & 3) == 0 ? 0u : (r & 3) == 1 ? eaxIn : lab::ret32();
    default:  return (r & 2) ? ((eaxIn & 0xFFFFFF00u) | (r & 1)) : ((lab::ret32() & 0xFFFFFF00u) | (r & 1));
    }
}
__declspec(naked) void MO203() {
    __asm {
        push eax
        push ecx
        push 203
        call HO
        add  esp, 12
        ret
    }
}
__declspec(naked) void MO193() {
    __asm {
        push eax
        push ecx
        push 193
        call HO
        add  esp, 12
        ret
    }
}
__declspec(naked) void MO206() {
    __asm {
        push eax
        push ecx
        push 206
        call HO
        add  esp, 12
        ret
    }
}
__declspec(naked) void MO204() {
    __asm {
        push eax
        push ecx
        push 204
        call HO
        add  esp, 12
        ret
    }
}
uint32_t __cdecl H177(void* ecxv, uint32_t eaxIn, void* r, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    lab::rec(177, ecxv, b, c, d, e, f, eaxIn);
    logObj(r, 0x70);
    const uint32_t x = lab::ret32();
    return (x & 4) ? ((eaxIn & 0xFFFFFF00u) | (x & 1)) : ((x & 0xFFFFFF00u) | ((x >> 3) & 1));
}
__declspec(naked) void M177() {                                 // RET 0x18
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push eax
        push ecx
        call H177
        add  esp, 32
        ret  24
    }
}
uint32_t __fastcall M613980(void* self, void*, void* w, uint32_t e) {
    lab::rec(0x00613980, self, e);
    logObj(w, 0);
    for (int k = 0; k < 3; ++k) lab::put32(w, 4 * k, fbits(((int32_t)(lab::ret32() % 2001) - 1000) / 10.0f));
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 3) != 0 ? 1u : 0u);
}
void __cdecl HDist(void* w, void* v) {
    lab::rec(0x005C1E00, nullptr);
    logObj(w, 12);
    logObj(v, 12);
    const uint32_t r = lab::ret32() % 8;
    g_dist = r == 0 ? 0x7FC00000u : r == 1 ? fbits(500.0f) : r == 2 ? fbits(2e6f) : r == 3 ? 0x49742400u : fbits((float)(lab::ret32() % 100000) / 10.0f);
}
__declspec(naked) void M5C1E00() {                              // __fastcall(ECX = w, EDX = v), float in ST0, RET 0
    __asm {
        push edx
        push ecx
        call HDist
        add  esp, 8
        fld  dword ptr [g_dist]
        ret
    }
}
uint32_t __cdecl H613950(void* ecxv, uint32_t eaxIn, uint32_t w, void* v) {
    lab::rec(0x00613950, ecxv, w, eaxIn == w ? 1u : 0u);
    logObj(v, 12);
    const uint32_t r = lab::ret32() % 3;
    return r == 0 ? 0u : r == 1 ? eaxIn : lab::ret32();
}
__declspec(naked) void M613950() {                              // RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H613950
        add  esp, 16
        ret  8
    }
}
uint32_t __fastcall M5C5CC0(void* self, void*) {
    lab::rec(0x005C5CC0, nullptr);
    logObj(self, 0);
    fillObj(self, 0x70);
    return lab::ret32();
}
uint32_t __fastcall M44DEC0(void* self, void*, void* r, uint32_t a, uint32_t b) {
    lab::rec(0x0044DEC0, self, a, b);
    logObj(r, 0x70);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00509BC0, 900, ZTRACKLNKHM2_vf085) {
    lab::EaxThunk th(0x00509BC0);
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00613980, (void*)&M613980);
    cm.mock(0x005C1E00, (void*)&M5C1E00);
    cm.mock(0x00613950, (void*)&M613950);
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x00613840, (void*)&lab::MockBool<0x00613840>::fn);
    cm.mock(0x00464B20, (void*)&lab::MockU32<0x00464B20>::fn);
    cm.mock(0x005C5CC0, (void*)&M5C5CC0);
    cm.mock(0x0044DEC0, (void*)&M44DEC0);
    cm.sites({0x00509BF1, 0x00509CA5, 0x00509CB6, 0x00509CF6, 0x00509D15, 0x00509D46, 0x00509D7D, 0x00509DF4, 0x00509E21, 0x00509E47, 0x00509E78,
              0x00509E8A, 0x00509E9B, 0x00509F28, 0x00509F36});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_retPtrs = {g_com};
    lab::MockVT vt, gvt, cvt, ovt, evt;
    vt.set(34, (void*)&MV34);
    vt.set(203, (void*)&lab::MockBool<203, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(303, (void*)&lab::MockU32<303, uint32_t>::fn);
    vt.set(304, (void*)&lab::MockU32<304, uint32_t>::fn);
    vt.set(311, (void*)&M311);
    vt.set(337, (void*)&lab::MockZ<337>::fn);
    vt.set(407, (void*)&lab::MockU32<407>::fn);
    vt.set(414, (void*)&lab::MockU32<414>::fn);
    gvt.set(221, (void*)&MG221);
    gvt.set(34, (void*)&MV34);
    gvt.set(344, (void*)&lab::MockU32<344, uint32_t>::fn);
    cvt.set(34, (void*)&MCom34);
    ovt.set(203, (void*)&MO203);
    ovt.set(193, (void*)&MO193);
    ovt.set(206, (void*)&MO206);
    ovt.set(204, (void*)&MO204);
    evt.set(177, (void*)&M177);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_geo, sizeof g_geo);
    sc.add(g_com, sizeof g_com);
    sc.add(g_o, sizeof g_o);
    sc.add(g_x, sizeof g_x);
    sc.add(g_E, sizeof g_E);
    g_sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_geo, sizeof g_geo);
        lab::fill(c.rng, g_com, sizeof g_com);
        lab::fill(c.rng, g_o, sizeof g_o);
        lab::fill(c.rng, g_x, sizeof g_x);
        lab::fill(c.rng, g_E, sizeof g_E);
        g_sys.fill(c.rng);
        lab::putp(g_self, 0, vt.slot);
        lab::putp(g_geo, 0, gvt.slot);
        lab::putp(g_com, 0, cvt.slot);
        lab::putp(g_o, 0, ovt.slot);
        lab::putp(g_x, 0, ovt.slot);
        lab::putp(g_E, 0, evt.slot);
        lab::putp(g_sys.engine, 0xAD8, g_E);
        const uint32_t x = c.rng.u32();
        g_self[0x7A4] = (x & 7) == 0 ? (uint8_t)(c.rng.u32() | 1) : (uint8_t)(c.rng.u32() & 0xFE);
        if ((x >> 3) & 1) lab::put32(g_self, 0x762, 0);
        lab::put32(g_self, 0x766, ((x >> 4) & 1) ? (c.rng.u32() | 0x80000000u) : (c.rng.u32() & 0x7FFFFFFFu));
        if (((x >> 5) & 3) != 0) lab::put32(g_self, 0x76A, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { g_lastName = 0; th.set(x); return original(g_self); },
                  [&] { g_lastName = 0; return h2::impl::ZTRACKLNKHM2_vf085(g_self, x); });
    }
    lab::g_retPtrs.clear();
}
