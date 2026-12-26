// Differential test: ZCoverBlock_vf083 (0x0050F3A0) against the original code. Callees, all mocked:
//   this->vf33 (slot 33, two output pointers: the mock writes the 36-byte matrix behind the first and the vec3 behind the second (a stack vec3, or this+0x25 in the first call), and sometimes the
//   whole room from the lowest pointer to the frame top = A + 0x24), direct calls 0x005C5CC0 (writes [G+0x34] = 1.0f, [G+0x44] = 0, byte [G+0x6C] = 1 exactly like the real callee, so the
//   fields the first trace call sees are defined), 0x005C1EF0 (vec *= scalar: logs the vec and sometimes overwrites it), 0x005C1F10 (negate: logs the vec, sometimes overwrites it),
//   C2->vf177 (engine+0xAD8 object; logs only the bytes of the 0x70-byte trace record that the function initialised, sometimes wipes the whole room from G to the frame top, returns AL = 0/1
//   with random bits 8..31), sysif->vf73 (NAKED: returns a float in ST0 from a boundary set around 0.5 incl. NaN/inf/-0, and EAX = its entry EAX or a random value; the function returns
//   (EAX high half) | the live x87 status word after FCOMP, compared in full; `fnclex` runs before both runs). [this+0x18] is zero / non-zero (1..4 and random) to reach every exit.
//   Run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCoverBlock_vf083.cpp"

namespace {
alignas(16) uint8_t g_self[0x80];
alignas(16) uint8_t g_c2[0x20];
lab::MockVT g_selfvt, g_c2vt;
int g_calls33 = 0;
uint8_t* g_top = nullptr;
uint32_t g_f73 = 0;

void ClearFpu() { __asm { fnclex } }

uint32_t rndF(lab::Rng& r) { return lab::specialF32(r); }
void wipe(uint8_t* lo, uint8_t* hi) {
    const size_t n = (size_t)(hi - lo);
    memset(lo, (int)lab::ret32(), n);
    for (unsigned k = 0; k < 4; ++k) lab::put32(lo, 4 * (lab::ret32() % (n / 4)), lab::ret32());
}

void __fastcall Vf33(void* self, void*, void* out1, void* out2) {
    uint8_t* o1 = static_cast<uint8_t*>(out1);
    uint8_t* o2 = static_cast<uint8_t*>(out2);
    const bool in2 = o2 >= g_self && o2 < g_self + sizeof g_self;
    lab::rec(33, self, in2 ? (uint32_t)(o2 - g_self) : 0xFFFF0000u);
    if (g_calls33++ == 0) g_top = o1 + 0x24;
    const uint32_t m = lab::ret32() & 3;
    if (m == 0 && !in2) {
        uint8_t* lo = o1 < o2 ? o1 : o2;
        wipe(lo, g_top);                                                  // the whole room from the lowest pointer to the frame top
    } else {
        for (unsigned k = 0; k < 9; ++k) lab::put32(o1, 4 * k, (lab::ret32() & 3) == 0 ? lab::specialF32(lab::g_env.ret) : lab::ret32());
        if (!in2 || (lab::ret32() & 1)) for (unsigned k = 0; k < 3; ++k) lab::put32(o2, 4 * k, lab::ret32());
    }
}
void __fastcall M5CC0(void* g, void*) {
    lab::put32(g, 0x34, 0x3F800000u);
    lab::put32(g, 0x44, 0u);
    static_cast<uint8_t*>(g)[0x6C] = 1;
}
void __fastcall M1EF0(void* v, void*, uint32_t scale) {
    lab::rec(0x005C1EF0, nullptr, scale);
    for (unsigned k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(v, 4 * k));
    if (lab::ret32() & 1) for (unsigned k = 0; k < 3; ++k) lab::put32(v, 4 * k, lab::ret32());
}
void __fastcall M1F10(void* v, void*) {
    lab::rec(0x005C1F10, nullptr);
    for (unsigned k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(v, 4 * k));
    if (lab::ret32() & 1) for (unsigned k = 0; k < 3; ++k) lab::put32(v, 4 * k, lab::ret32());
}
uint32_t __fastcall Vf177(void* self, void*, void* g, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    lab::rec(177, self, a, b, c, d, e);
    for (unsigned k = 0; k < 6; ++k) lab::g_env.log.push_back(lab::get32(g, 4 * k));
    lab::g_env.log.push_back(lab::get32(g, 0x34));
    lab::g_env.log.push_back(lab::get32(g, 0x44));
    lab::g_env.log.push_back(static_cast<uint8_t*>(g)[0x6C]);
    const uint32_t r = lab::ret32();
    if ((lab::ret32() & 3) == 0) wipe(static_cast<uint8_t*>(g), g_top);
    return (r & 0xFFFFFF00u) | ((lab::ret32() & 1) ? 1u + (lab::ret32() & 0x7E) : 0u);
}
uint32_t __cdecl LogF73(void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(73, self, a, b);
    const uint32_t r = lab::ret32();
    static const uint32_t k[] = {0x3E800000u, 0x3F000000u, 0x3EFFFFFFu, 0x3F000001u, 0x7FC00000u, 0x7F800000u, 0xFF800000u, 0x80000000u, 0x00000000u, 0x3F800000u, 0xBF000000u};
    const uint32_t s = lab::ret32();
    g_f73 = (s & 3) == 0 ? (lab::ret32() & 0xBFFFFFFFu) : k[(s >> 2) % (sizeof k / sizeof k[0])];   // random bits with bit 30 clear: no NaN-signalling surprises
    if ((g_f73 & 0x7F800000u) == 0x7F800000u && (g_f73 & 0x007FFFFFu)) g_f73 |= 0x00400000u;       // quiet any NaN
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock73() {                                     // __thiscall(this, a, b) RET 8, returns a float in ST0; ECX = this, EAX = entry EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call LogF73
        add  esp, 16
        fld  dword ptr [g_f73]
        ret  8
    }
}
} // namespace

LAB_TEST(0x0050F3A0, 484, ZCoverBlock_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050F3A0;
    lab::SysIf sys;
    lab::CallMocks cm;
    cm.mock(0x005C5CC0, (void*)&M5CC0);
    cm.mock(0x005C1EF0, (void*)&M1EF0);
    cm.mock(0x005C1F10, (void*)&M1F10);
    cm.sites({0x0050F3EC, 0x0050F426, 0x0050F447, 0x0050F475});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_selfvt.set(33, (void*)&Vf33);
    g_c2vt.set(177, (void*)&Vf177);
    sys.vt.set(73, (void*)&Mock73);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_c2, sizeof g_c2);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_c2, sizeof g_c2);
        sys.fill(c.rng);
        lab::putp(g_self, 0, g_selfvt.slot);
        lab::putp(g_c2, 0, g_c2vt.slot);
        lab::putp(sys.engine, 0xAD8, g_c2);
        switch (c.rng.below(6)) {
            case 0: case 1: case 2: lab::put32(g_self, 0x18, 0u); break;
            case 3: lab::put32(g_self, 0x18, 1 + c.rng.below(4)); break;
            case 4: lab::put32(g_self, 0x18, 0x80000000u); break;
            default: break;
        }
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { g_calls33 = 0; ClearFpu(); return original(g_self); },
                  [&] { g_calls33 = 0; ClearFpu(); return h2::impl::ZCoverBlock_vf083(g_self, nullptr); });
    }
}
