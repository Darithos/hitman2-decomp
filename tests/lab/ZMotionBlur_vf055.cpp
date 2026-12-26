// Differential test: ZMotionBlur_vf055 (0x0042EEA0) against the original code. Lab v2: five direct callees and one virtual slot are mocked; __ftol (0x005A145C) is NOT mocked (both
// sides run the real code, a pure FISTP-truncate helper):
//   0x0042F110  __thiscall(this, key, 0), RET 8: logs this and both arguments, returns one of three history-entry blocks or null (about 1 in 8)
//   0x005C1E00  REGISTER call (ECX = a, EDX = b), no stack args, plain RET, distance in ST0: logs both pointers and the six floats they point at, returns a scripted distance chosen so that
//               n = ftol(d * 0.25 + 1) hits 0 (d = -4, -5, NaN, huge), 1..16 exactly, 17..23 (clamped to 16), and 0xFFFFFFFF / huge values (unsigned: also clamped to 16)
//   0x005C2C10  REGISTER call (ECX = out, EDX = src) + 2 stack args (ptr, t) RET 8: logs src, ptr and the BITS of t, writes 3 scripted dwords to out
//   0x005C2650  REGISTER call (ECX = out, EDX = src) + 2 stack args (ptr, t) RET 8: logs src, ptr and the bits of t, writes all 9 scripted dwords to out
//   0x005C2080  REGISTER call (ECX = dst, EDX = src), plain RET: logs both, copies 9 dwords like the real code (rep movsd)
//   vtable slot 93 of the object (this = obj; args f8, &outB, &outA): logs obj and f8 and the 9 + 3 dwords the two out-buffers hold (they are stack buffers: compared by VALUE, so
//               every byte of both buffers must have been written by the right mock), then (often) re-points this->0x8 to a new value so the per-iteration re-read is checked
// The x87 TOP field and exception flags are compared after each case (a leaked FPU stack slot or a different instruction mix shows up). Each loop iteration's t is compared bit for bit.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMotionBlur_vf055.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_ents[3] = {nullptr, nullptr, nullptr};

__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }

uint32_t __fastcall M42F110(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x0042F110, self, a, b);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_ents[(r >> 4) % 3]));
}
float __cdecl H5C1E00(const uint32_t* a, const uint32_t* b) {
    lab::rec(0x005C1E00, nullptr, a, b);
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(a[i]);
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(b[i]);
    const uint32_t r = lab::ret32();
    const uint32_t nt = (r >> 8) % 24;
    switch (r % 16) {
        case 0: case 1: case 2: case 3: case 4: case 5: return 4.0f * (float)nt - 4.0f;    // n = nt exactly (0 at d = -4)
        case 6: return -5.0f;                                                              // -0.25 -> truncates to 0
        case 7: return -8.0f;                                                              // n = -1 = 0xFFFFFFFF (unsigned: > 16)
        case 8: { const uint32_t nan = 0x7FC00000u; float f; memcpy(&f, &nan, 4); return f; }
        case 9: { const uint32_t inf = 0x7F800000u; float f; memcpy(&f, &inf, 4); return f; }
        case 10: return 1.0e10f;
        case 11: return -1.0e10f;
        case 12: return 8.6e9f;                                                            // n ~ 2.15e9
        case 13: return 2.0e12f;                                                           // 64-bit result: low dword is what counts
        case 14: return 1.0e20f;                                                           // beyond 2^63: indefinite integer, low dword 0
        default: return (float)((r >> 8) & 0xFFFF) / 256.0f;                               // 0 .. 256
    }
}
__declspec(naked) void M5C1E00() {                      // ECX = a, EDX = b, result in ST0, RET 0
    __asm {
        push edx
        push ecx
        call H5C1E00
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M5C2C10(uint32_t* out, const void* src, const void* ptr, uint32_t t) {
    lab::rec(0x005C2C10, nullptr, src, ptr, t);
    for (int i = 0; i < 3; ++i) out[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M5C2650(uint32_t* out, const void* src, const void* ptr, uint32_t t) {
    lab::rec(0x005C2650, nullptr, src, ptr, t);
    for (int i = 0; i < 9; ++i) out[i] = lab::ret32();
    return lab::ret32();
}
void __fastcall M5C2080(void* dst, const void* src) {
    lab::rec(0x005C2080, nullptr, dst, src);
    memcpy(dst, src, 36);
}
uint32_t __fastcall Slot93(void* self, void*, uint32_t f8, const uint32_t* b, const uint32_t* a) {
    lab::rec(93, self, f8);
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(b[i]);
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(a[i]);
    const uint32_t k = lab::ret32();
    if (k & 3) lab::put32(g_self, 0x8, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042EEA0, 274, ZMotionBlur_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, const void*, const void*);        // RET 16
    const Fn original = (Fn)0x0042EEA0;
    lab::MockVT vt;
    vt.set(93, (void*)&Slot93);
    lab::CallMocks cm;
    cm.mock(0x0042F110, (void*)&M42F110);
    cm.mock(0x005C1E00, (void*)&M5C1E00);
    cm.mock(0x005C2C10, (void*)&M5C2C10);
    cm.mock(0x005C2650, (void*)&M5C2650);
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.sites({0x0042EEBA, 0x0042EEDE, 0x0042EF3D, 0x0042EF4F, 0x0042EF94});                    // 0x0042EEEF (__ftol) stays real
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60], obj[0x40], ents[3][0x60], mat[0x30], pos[0x20];
    g_self = self;
    for (int k = 0; k < 3; ++k) g_ents[k] = ents[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (auto& e : ents) sc.add(e, sizeof e);
    sc.add(mat, sizeof mat);
    sc.add(pos, sizeof pos);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        for (auto& e : ents) { lab::fill(c.rng, e, sizeof e); e[0x40] = (c.rng.u32() & 1) ? 0 : static_cast<uint8_t>(c.rng.u32() | 1); }
        lab::fill(c.rng, mat, sizeof mat);
        lab::fill(c.rng, pos, sizeof pos);
        lab::putp(obj, 0, vt.slot);
        const uint32_t flag = (c.rng.below(8) == 0) ? 0u : (c.rng.u32() | 1u);
        const uint32_t sw0 = FpuSw();
        Fnclex();
        uint32_t swO = 0, swM = 0;
        const uint32_t pre = FpuSw() & 0x3800;
        c.eq32(pre, 0, "x87 TOP before");
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self, obj, flag, mat, pos); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZMotionBlur_vf055(self, nullptr, obj, flag, mat, pos); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
        (void)sw0;
    }
}
