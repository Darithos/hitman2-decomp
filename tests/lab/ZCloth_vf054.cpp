// Differential test: ZCloth_vf054 (0x00436DA0) against the original code. Lab v2: its only call, the cloth draw routine 0x00436E40 (__thiscall, 5 stack dwords, RET 0x14), is mocked.
// The mock logs `this`, the four plain arguments and the 36-byte matrix copy BY VALUE (the local lives on the stack, its address differs between the two runs), then overwrites
// ALL 36 bytes of that copy (the whole room the original reserves), scribbles the +0x6C dword of both candidate shapes and sometimes re-points this->0x8 at the other shape:
// the function must restore the OLD shape's saved +0x6C into the NEW shape and return the NEW pointer (this->0x8 is re-read after the call).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCloth_vf054.cpp"

namespace {
uint8_t* g_shape[2];
uint32_t __fastcall ZCloth_vf054_M436E40(void* self, void*, uint32_t a1, uint32_t a2, uint32_t* m, uint32_t a4, uint32_t a5) {
    lab::rec(0x00436E40, self, a1, a2, a4, a5);
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(m[k]);          // the reversed-row copy, by value
    for (int k = 0; k < 9; ++k) m[k] = lab::ret32();                     // the whole 36-byte region
    lab::put32(g_shape[0], 0x6C, lab::ret32());
    lab::put32(g_shape[1], 0x6C, lab::ret32());
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(self, 8, g_shape[(r >> 1) & 1]);                // replace the shape (maybe by the same one)
    return lab::ret32();
}
}

LAB_TEST(0x00436DA0, 125, ZCloth_vf054) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, const void*, uint32_t, uint32_t);   // RET 0x1c; EAX = this->0x8 after the call
    const Fn original = (Fn)0x00436DA0;
    lab::CallMocks cm;
    cm.mock(0x00436E40, (void*)&ZCloth_vf054_M436E40);
    cm.sites({0x00436E0A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t shape[2][0x80];
    alignas(16) uint8_t mat[0x40];                                       // the source matrix (9 dwords used)
    g_shape[0] = shape[0];
    g_shape[1] = shape[1];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(shape[0], sizeof shape[0]);
    sc.add(shape[1], sizeof shape[1]);
    sc.add(mat, sizeof mat);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, shape[0], sizeof shape[0]);
        lab::fill(c.rng, shape[1], sizeof shape[1]);
        lab::fill(c.rng, mat, sizeof mat);
        lab::putp(self, 8, shape[c.rng.u32() & 1]);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a6 = c.rng.u32(), a7 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, mat, a6, a7); },
                  [&] { return h2::impl::ZCloth_vf054(self, nullptr, a1, a2, a3, a4, mat, a6, a7); });
    }
}
