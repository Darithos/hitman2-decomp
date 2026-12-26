// Differential test: ZActor_vf367 (0x00469880) against the original code. Lab v2: all calls are virtual calls on `this` (mocked vtable), the function has no direct callees and no globals.
//   * slots 371..374 (+0x5CC..+0x5D8, RET 4): return a random FULL EAX (it is the function's EAX when the flag at this+0x5AD is set afterwards); they sometimes flip the flag dword (the original re-reads
//     it after the call) and slot 373 receives the this+0x67A dword.
//   * slot 33 (RET 8; args &B, &A): writes 9 scripted dwords through the first pointer (the matrix region: to the end of the original's 0x30-byte frame) and 3 through the second; slot 362 (RET 8;
//     args &A, 1) writes 3 scripted dwords (the position, with NaN-ish patterns too) through the first pointer; slot 32 (RET 8; args &B, &A) logs the 12 dwords it can read through them. The stack
//     addresses are not logged (they differ per run); the log shows the pointer DIFFERENCE (must be 0xC: B = A + 12 as in the original's frame) and the contents.
//   * this+0x670 is driven over 0..3 and values > 3 (4, 5, 0xFFFFFFFF, random); the flag dword this+0x5AD is zero / non-zero (also with only a high byte set: it is a 4-byte compare).
//   Compared: full EAX, the call log, the post-state of this (0x57C/0x580/0x584 copies of the position, 0x66F, 0x56C, 0x568).
#include "lab.h"
#include "../../src/player/ZActor_vf367.cpp"

namespace {
alignas(16) uint8_t g_self[0x700];
lab::MockVT g_vt;

template <unsigned SLOT> uint32_t __fastcall S371x(void* self, void*, uint32_t a) {
    lab::rec(SLOT, self, a);
    const uint32_t r = lab::ret32();
    if (r & 0x10) lab::put32(g_self, 0x5AD, (r & 0x20) ? 0u : (r | 0x01000000u));       // flip the flag behind the caller's back
    return lab::ret32();
}
uint32_t __fastcall S33(void* self, void*, uint32_t* first, uint32_t* second) {
    lab::rec(33, self, (uint32_t)((uintptr_t)first - (uintptr_t)second));
    for (int i = 0; i < 9; ++i) first[i] = lab::ret32();                                   // 36 bytes: the whole region behind &B
    for (int i = 0; i < 3; ++i) second[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall S362(void* self, void*, uint32_t* p, uint32_t one) {
    lab::rec(362, self, one);
    for (int i = 0; i < 3; ++i) p[i] = lab::specialF32(lab::g_env.ret);
    return lab::ret32();
}
uint32_t __fastcall S32(void* self, void*, uint32_t* b, uint32_t* a) {
    lab::rec(32, self, (uint32_t)((uintptr_t)b - (uintptr_t)a));
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(b[i]);
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(a[i]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00469880, 214, ZActor_vf367) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00469880;
    g_vt.set(371, (void*)&S371x<371>);
    g_vt.set(372, (void*)&S371x<372>);
    g_vt.set(373, (void*)&S371x<373>);
    g_vt.set(374, (void*)&S371x<374>);
    g_vt.set(33, (void*)&S33);
    g_vt.set(362, (void*)&S362);
    g_vt.set(32, (void*)&S32);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    static const uint32_t kSel[] = {0, 1, 2, 3, 4, 5, 0xFFFFFFFFu, 0x80000000u, 0x100u, 0x7FFFFFFFu};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::putp(g_self, 0, g_vt.slot);
        const uint32_t k = c.rng.below(8);
        lab::put32(g_self, 0x670, k < 5 ? (uint32_t)(k % 4) : kSel[c.rng.below(sizeof kSel / sizeof kSel[0])]);
        const uint32_t f = c.rng.below(4);
        lab::put32(g_self, 0x5AD, f < 2 ? 0u : f == 2 ? 0x01000000u : c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self); }, [&] { return h2::impl::ZActor_vf367(g_self, nullptr); });
    }
}
