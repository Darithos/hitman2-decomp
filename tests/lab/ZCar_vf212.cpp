// Differential test: ZCar_vf212 (0x00591B30) against the original code. Lab v2: the one direct call 0x004475A0 (__stdcall, two float arguments passed as raw dwords, RET 8, a
// float result in ST0) is mocked: it logs both arguments and returns a scripted float (sometimes a special value: NaN, infinity, denormal).
// The first argument is a float compared with the constant 0.0 at 0x0063B7F0 (+0, -0, NaN, infinities, random bits, tiny/huge values); the full EAX (= the raw second
// argument) is compared, together with the three fields the function writes (+0x1024, +0x1028, +0x102C).
// Run at the three x87 precision controls (FNLAB_PC=24 / 53 / 64): the product a1 * 0.05 and the stored float follow the live control word in both versions.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZCar_vf212.cpp"

namespace {
float __stdcall M4475A0(uint32_t a, uint32_t b) {
    lab::rec(0x004475A0, nullptr, a, b);
    const uint32_t r = lab::ret32();
    uint32_t bits;
    if ((r & 7) == 0) bits = lab::specialF32(lab::g_env.ret);
    else { const float f = lab::g_env.ret.f(-1000.0f, 1000.0f); memcpy(&bits, &f, 4); }
    float out;
    memcpy(&out, &bits, 4);
    return out;
}
} // namespace

LAB_TEST(0x00591B30, 74, ZCar_vf212) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // EAX = the raw second argument
    const Fn original = (Fn)0x00591B30;
    lab::CallMocks cm;
    cm.mock(0x004475A0, (void*)&M4475A0);
    cm.sites({0x00591B57});                                                   // the `call 0x004475a0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1050];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a1;
        switch (i % 8) {
            case 0: a1 = 0x00000000u; break;                                   // +0.0 -> equal: nothing is computed
            case 1: a1 = 0x80000000u; break;                                   // -0.0 -> equal as well
            case 2: a1 = 0x7FC00000u; break;                                   // quiet NaN -> unordered: computed
            case 3: a1 = 0x7FA00000u; break;                                   // signalling NaN
            case 4: a1 = 0x00000001u; break;                                   // smallest denormal: unequal
            case 5: a1 = lab::specialF32(c.rng); break;
            default: { const float f = c.rng.f(-100.0f, 100.0f); memcpy(&a1, &f, 4); break; }
        }
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZCar_vf212(self, nullptr, a1, a2, a3); });
    }
}
