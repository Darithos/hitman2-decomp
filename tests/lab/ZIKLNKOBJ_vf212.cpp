// Differential test: ZIKLNKOBJ_vf212 (0x004711A0) against the original code. x87: run it at FNLAB_PC=24, 53 and 64 (the vector difference is computed on the live FPU in both).
//
//   slot 34 (0x88)   vf034(vec): the mock fills the WHOLE 60 bytes from `vec` to the end of the original's 0x44-byte frame (vec, out, mat) with scripted data, the first three dwords being
//                    special floats (0, +-1, denormal, huge, NaN incl. signalling, inf): a frame smaller than the original's would smash the stack here (R2)
//   0x005C1F10       (negate the three floats at ECX) is NOT mocked: it is pure x87 and runs for real on both sides, so the negated vector is visible to the next mock
//   0x005C4090       __fastcall-like: ECX = matrix buffer, EDX = the vector, one stack argument (RET 4). The mock logs the vector BY VALUE (stack addresses differ) and the argument, then fills the
//                    whole 36-byte matrix buffer with scripted bytes
//   slot 211 (0x34C) vf211(mat, vec): logs both by value (matrix 9 dwords, vector 3 dwords); its random full EAX is the function's return value (compared in full)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf212.cpp"

namespace {
uint32_t __fastcall Slot34(void* self, void*, uint32_t* vec) {
    lab::rec(34, self);
    vec[0] = lab::specialF32(lab::g_env.ret);
    vec[1] = lab::specialF32(lab::g_env.ret);
    vec[2] = lab::specialF32(lab::g_env.ret);
    for (int k = 3; k < 15; ++k) vec[k] = lab::ret32();                        // out + mat: up to the end of the original's frame
    return lab::ret32();
}
uint32_t __fastcall M5C4090(void* mat, void* vecEdx, uint32_t a) {
    const uint32_t* v = static_cast<const uint32_t*>(vecEdx);
    lab::rec(0x005C4090, nullptr, a, v[0], v[1], v[2]);
    uint32_t* m = static_cast<uint32_t*>(mat);
    for (int k = 0; k < 9; ++k) m[k] = lab::ret32();                           // the whole 36-byte matrix
    return lab::ret32();
}
uint32_t __fastcall Slot211(void* self, void*, const uint32_t* mat, const uint32_t* vec) {
    lab::rec(211, self);
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(mat[k]);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(vec[k]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004711A0, 160, ZIKLNKOBJ_vf212) {
    typedef uint32_t(__thiscall * Fn)(void*, const float*);
    const Fn original = (Fn)0x004711A0;
    lab::CallMocks cm;
    cm.mock(0x005C4090, (void*)&M5C4090);
    cm.sites({0x0047121F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(34, (void*)&Slot34);
    vt.set(211, (void*)&Slot211);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arg[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::putp(self, 0, vt.slot);
        for (int k = 0; k < 3; ++k) { if (c.rng.below(3) == 0) lab::put32(arg, 4 * k, lab::specialF32(c.rng)); else lab::putF(arg, 4 * k, c.rng.f(-100.0f, 100.0f)); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, reinterpret_cast<const float*>(arg)); },
                  [&] { return h2::impl::ZIKLNKOBJ_vf212(self, nullptr, reinterpret_cast<const float*>(arg)); });
    }
}
