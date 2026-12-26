// Differential test: ZLightOverlay_vf000 (0x0047AE20) against the original code. Lab v2: the three direct callees (all __thiscall on the object at this+0x8, RET 4) are mocked:
//   0x005BA9B0(vec*)    logs its ECX and the six dwords at vec (the vector and the zero vector above it: the original's whole 0x18-byte frame is initialised before this call), returns a random EAX
//   0x005BBCC0(float)   logs its ECX and the argument BITS (a signalling NaN in this+0x18 must arrive quieted by the FLD/FSTP round trip), returns a random EAX
//   0x005BBD00(vec*)    logs its ECX and the three dwords at vec (zeros), returns a random FULL EAX: the original returns it unchanged
// Every mock also (about half of the time) overwrites the float at this+0x18 and the object pointer at this+0x8 with scripted values, so the original's re-reads (the float for the
// 0x005BBCC0 argument, the pointer before EACH of the three calls) are checked in position. The float at this+0x18 is a signalling NaN / special value a lot of the time.
// The x87 status word (TOP and the sticky exception flags raised by the FLD/FSTP copies) is compared after each case.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLightOverlay_vf000.cpp"

namespace {
uint8_t* g_self = nullptr;
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }
void Scribble() {
    const uint32_t k = lab::ret32();
    if (k & 1) lab::put32(g_self, 0x18, (k & 2) ? lab::specialF32(lab::g_env.ret) : lab::ret32());
    if (k & 4) lab::put32(g_self, 0x08, lab::ret32());                    // another object pointer (never dereferenced)
}
uint32_t __fastcall M5BA9B0(void* obj, void*, const uint32_t* v) {
    lab::rec(0x005BA9B0, obj);
    for (int i = 0; i < 6; ++i) lab::g_env.log.push_back(v[i]);
    Scribble();
    return lab::ret32();
}
uint32_t __fastcall M5BBCC0(void* obj, void*, uint32_t bits) {
    lab::rec(0x005BBCC0, obj, bits);
    Scribble();
    return lab::ret32();
}
uint32_t __fastcall M5BBD00(void* obj, void*, const uint32_t* v) {
    lab::rec(0x005BBD00, obj);
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(v[i]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047AE20, 97, ZLightOverlay_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);                             // no stack args, plain RET
    const Fn original = (Fn)0x0047AE20;
    lab::CallMocks cm;
    cm.mock(0x005BA9B0, (void*)&M5BA9B0);
    cm.mock(0x005BBCC0, (void*)&M5BBCC0);
    cm.mock(0x005BBD00, (void*)&M5BBD00);
    cm.sites({0x0047AE5B, 0x0047AE6A, 0x0047AE77});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x40];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        for (int k = 0; k < 2; ++k)
            if (c.rng.u32() & 1) lab::put32(self[k], 0x18, lab::specialF32(c.rng));
        void* const obj = self[c.rng.u32() & 1];
        g_self = static_cast<uint8_t*>(obj);
        uint32_t swO = 0, swM = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(obj); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZLightOverlay_vf000(obj, nullptr); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / sticky exception flags: the FLD/FSTP copies)");
    }
}
