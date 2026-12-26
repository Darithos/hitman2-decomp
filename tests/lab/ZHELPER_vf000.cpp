// Differential test: ZHELPER_vf000 (0x00441E70) against the original code. Lab v2: the four calls on the owner object (0x5BBCE0, 0x5BBD00, 0x5BA9B0, 0x5BBCC0) are mocked
// (the two that receive the R vector log its three dwords); the leaf float helpers 0x5C25D0 / 0x5C2610 / 0x5C1F30 / 0x5C1EF0 run for real on both sides.
// The returned EAX is the (random) result of the LAST mock call (0x5BBCC0). x87: run at FNLAB_PC=24, 53 and 64. Inputs are finite floats (NaN-free), boundary values
// (+-70, +-0, the 1e38 initial min/max, equal components) are driven explicitly.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHELPER_vf000.cpp"

namespace {
uint32_t __fastcall MLog3(uint32_t addr, const uint32_t* p, void* self) {
    lab::rec(addr, self);
    lab::g_env.log.push_back(p[0]);
    lab::g_env.log.push_back(p[1]);
    lab::g_env.log.push_back(p[2]);
    return lab::ret32();
}
uint32_t __fastcall M5BBD00(void* self, void*, const uint32_t* p) { return MLog3(0x5BBD00, p, self); }
uint32_t __fastcall M5BA9B0(void* self, void*, const uint32_t* p) { return MLog3(0x5BA9B0, p, self); }
uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
float pickF(lab::Rng& r) {
    switch (r.below(10)) {
    case 0: return 70.0f;
    case 1: return -70.0f;
    case 2: return 0.0f;
    case 3: return -0.0f;
    case 4: { uint32_t u = 0x7E967699u; float f; memcpy(&f, &u, 4); return f; }
    case 5: { uint32_t u = 0xFE967699u; float f; memcpy(&f, &u, 4); return f; }
    case 6: return r.f(-1000.0f, 1000.0f);
    case 7: return r.f(-1e-3f, 1e-3f);
    default: return r.f(-100.0f, 100.0f);
    }
}
} // namespace

LAB_TEST(0x00441E70, 551, ZHELPER_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00441E70;
    lab::CallMocks cm;
    cm.mock(0x005BBCE0, (void*)&lab::MockU32<0x005BBCE0, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005BBD00, (void*)&M5BBD00);
    cm.mock(0x005BA9B0, (void*)&M5BA9B0);
    cm.mock(0x005BBCC0, (void*)&lab::MockU32<0x005BBCC0, uint32_t>::fn);
    cm.sites({0x00441E80, 0x0044201D, 0x0044205C, 0x0044208C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t owner[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 8, owner);
        for (int k = 0x1C; k <= 0x34; k += 4) lab::put32(self, k, fbits(pickF(c.rng)));
        if (c.rng.below(3) == 0) lab::put32(self, 0x28, lab::get32(self, 0x1C));          // equal vectors
        const uint32_t sel = c.rng.below(5);
        uint8_t fl = (uint8_t)c.rng.u32();
        if (sel == 0) fl = 0;
        if (sel == 1) fl = 0xFF;
        self[0x18] = fl;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHELPER_vf000(self, nullptr); });
    }
}
