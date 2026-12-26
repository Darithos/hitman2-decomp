// Differential test: ZActor_vf033 (0x00465360) against the original code. Lab v2: the direct calls 0x005C2080 (register convention ECX=dst, EDX=src, 36-byte copy)
// and 0x0043D140 (thiscall thunk, 2 stack args) are mocked (tests/lab/callmock.h).
// Cases: this+0x54B null (base-method path, EAX = its result) / non-null (matrix copy, vector copy, EAX = obj[8]); the vector output may overlap the object's first dwords (the
// original loads and stores them strictly one after the other); the 0x005C2080 mock sometimes re-points this+0x54B (the original re-reads it after the call).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf033.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_alt = nullptr;
// 0x005C2080: ECX = dst (36 bytes written), EDX = src (36 bytes read; logged by value)
void __fastcall M5C2080(uint32_t* dst, const uint32_t* src) {
    lab::rec(0x005C2080, nullptr, (uint32_t)(uintptr_t)dst, (uint32_t)(uintptr_t)src);
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(src[k]);
    const uint32_t r = lab::ret32();
    for (int k = 0; k < 9; ++k) dst[k] = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_self, 0x54B, g_alt);                           // the original re-reads this+0x54B after the call
}
} // namespace

LAB_TEST(0x00465360, 76, ZActor_vf033) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00465360;
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.mock(0x0043D140, (void*)&lab::MockU32<0x0043D140, uint32_t, uint32_t>::fn);
    cm.sites({0x00465374, 0x004653A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x600];
    alignas(16) uint8_t big[0x200];                                              // object A (at +0x80) and the places the vector output can overlap
    alignas(16) uint8_t objB[0x80];
    alignas(16) uint8_t mat[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(big, sizeof big);
    sc.add(objB, sizeof objB);
    sc.add(mat, sizeof mat);
    g_self = self;
    g_alt = objB;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, big, sizeof big);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, mat, sizeof mat);
        uint8_t* const objA = big + 0x80;
        switch (c.rng.below(3)) {
            case 0: lab::put32(self, 0x54B, 0); break;
            default: lab::putp(self, 0x54B, objA); break;
        }
        uint8_t* vec = big + 0x20;
        uint8_t* matOut = mat;
        switch (c.rng.below(10)) {                                               // vector output overlapping the object / matrix output overlapping it
            case 0: vec = objA; break;
            case 1: vec = objA + 4; break;
            case 2: vec = objA + 8; break;
            case 3: vec = objA - 4; break;
            case 4: vec = objA - 8; break;
            case 5: vec = objA + 0xC; break;
            case 6: matOut = objA + 0x10; break;
            case 7: matOut = big + 0x100; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, matOut, vec); }, [&] { return h2::impl::ZActor_vf033(self, nullptr, matOut, vec); });
    }
}
