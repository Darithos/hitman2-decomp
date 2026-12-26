// Differential test: ZTreeGroup_vf192 (0x00456BF0) against the original code. Lab v2: the six direct calls are call mocks, slots 190 / 38 of `this` are vtable mocks.
// The original keeps a vec3 A, a vec3 B, the box (min / max vec3) and a 36-byte matrix in ONE 0x54-byte stack frame and passes their addresses to the callees; the mocks
// therefore log the CONTENTS (never the addresses) and write the whole structure the real callee writes (matrix 36 bytes, vectors 12 bytes), including the values the
// original reads back afterwards: A is rewritten by slot 38, B by 0x005C5FC0 (a custom ECX / EDX convention without stack arguments). Slot 38 also sometimes rewrites
// obj->+0x64, which the original re-reads just before the last call. The float results reach the log through 0x005C8150 (min and max logged bit for bit);
// vector components are random floats incl. +-0, +-inf, denormals (no NaN: x87 and SSE disagree on which payload wins when two NaNs meet).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf192.cpp"

namespace {
alignas(16) uint8_t g_self[0x100], g_obj[0x100];

float nanFree(lab::Rng& r) {
    for (;;) {
        const uint32_t v = lab::specialF32(r);
        if ((v & 0x7F800000u) == 0x7F800000u && (v & 0x007FFFFFu) != 0) continue;
        float f; memcpy(&f, &v, 4); return f;
    }
}
void fillFloats(void* p, int n) { for (int k = 0; k < n; ++k) { const float f = nanFree(lab::g_env.ret); memcpy((uint8_t*)p + 4 * k, &f, 4); } }
void logBytes(const void* p, int n) { for (int k = 0; k < n; ++k) lab::g_env.log.push_back(((const uint8_t*)p)[k]); }

// 0x005C2BE0: __thiscall, ECX = matrix (36 bytes), no stack args, plain RET
uint32_t __fastcall Ctor5C2BE0(void* mat, void*) { lab::rec(0x005C2BE0, nullptr); fillFloats(mat, 9); return lab::ret32(); }
// 0x005BCC50 / 0x005BCC30: __thiscall, ECX = obj, 1 stack arg = vec3 out
uint32_t __fastcall Get5BCC50(void* self, void*, void* out) { lab::rec(0x005BCC50, self); fillFloats(out, 3); return lab::ret32(); }
uint32_t __fastcall Get5BCC30(void* self, void*, void* out) { lab::rec(0x005BCC30, self); fillFloats(out, 3); return lab::ret32(); }
// 0x005BCED0: __thiscall, ECX = obj, (matrix out, vec3 in), RET 8
uint32_t __fastcall Build5BCED0(void* self, void*, void* mat, void* vec) {
    lab::rec(0x005BCED0, self);
    logBytes(mat, 36);                     // what 0x005C2BE0 left there
    logBytes(vec, 12);
    fillFloats(mat, 9);
    return lab::ret32();
}
// slot 38: this.vf38(matrix, vecA), RET 8: both may be rewritten; sometimes changes obj->+0x64
uint32_t __fastcall Slot38(void* self, void*, void* mat, void* vecA) {
    lab::rec(38, self);
    logBytes(mat, 36);
    logBytes(vecA, 12);
    const uint32_t r = lab::ret32();
    if (r & 1) fillFloats(mat, 9);
    if (r & 2) fillFloats(vecA, 3);
    if (r & 4) lab::put32(g_obj, 0x64, lab::ret32());
    return lab::ret32();
}
// 0x005C5FC0: ECX = matrix, EDX = vec3 (in/out), no stack arguments, plain RET
uint32_t __fastcall Rot5C5FC0(void* mat, void* vec) {
    lab::rec(0x005C5FC0, nullptr);
    logBytes(mat, 36);
    logBytes(vec, 12);
    fillFloats(vec, 3);
    return lab::ret32();
}
// 0x005C8150: __thiscall, ECX = ebx (the vf190 result), (key, min, max), RET 0xC; its EAX is the function's EAX
uint32_t __fastcall Final5C8150(void* self, void*, uint32_t key, void* vmin, void* vmax) {
    lab::rec(0x005C8150, self, key);
    logBytes(vmin, 12);
    logBytes(vmax, 12);
    return lab::ret32();
}
}

LAB_TEST(0x00456BF0, 218, ZTreeGroup_vf192) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00456BF0;
    lab::MockVT vt;
    vt.set(190, (void*)&lab::MockU32<190>::fn);
    vt.set(38, (void*)&Slot38);
    lab::CallMocks cm;
    cm.mock(0x005C2BE0, (void*)&Ctor5C2BE0);
    cm.mock(0x005BCC50, (void*)&Get5BCC50);
    cm.mock(0x005BCED0, (void*)&Build5BCED0);
    cm.mock(0x005BCC30, (void*)&Get5BCC30);
    cm.mock(0x005C5FC0, (void*)&Rot5C5FC0);
    cm.mock(0x005C8150, (void*)&Final5C8150);
    cm.sites({0x00456C15, 0x00456C21, 0x00456C32, 0x00456C3E, 0x00456C5F, 0x00456CBC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_obj, sizeof g_obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_obj, sizeof g_obj);
        lab::putp(g_self, 0, vt.slot);
        if (c.rng.below(6) == 0) lab::put32(g_obj, 0x64, 0);          // the early return
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_obj); },
                  [&] { return h2::impl::ZTreeGroup_vf192(g_self, nullptr, g_obj); });
    }
}
