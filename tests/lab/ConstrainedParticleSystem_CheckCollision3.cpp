// Differential test: ConstrainedParticleSystem::CheckCollision3 (0x004E19B0, plain RET, x87) against the original code. EAX compared in full (P0 & ~0xFF / 0 / (P2[1] & ~0xFF)).
// Fixtures: `this` (0x80 bytes: +0x0F unaligned pointer to the particle block, +0x50 the line-test byte, +0x5D pointer to the world object whose +0x14 is the collision list), the particle
// block (P0 = block + 0x104), the list object with a mock vtable, six "triangle" items (their +4 / +0x10 / +0x34 addresses are only passed on).
// Mocks:
//   list.vf18(&it) (slot 18): logs, writes the 12-byte iterator state (the second pass has only 12 bytes of room in the original's frame);
//   list.vf21(&it) (slot 21): logs the 12-byte state BY VALUE, steps it, returns an item pointer (3/4) or 0 (full EAX);
//   0x004E0D80 (sites 0x004E1A62 / 0x004E1BF2: ECX = &V, EDX = P0, 5 stack args, RET 0x14): logs EDX, D by value, the two item pointers, the last argument, and the FRAME LAYOUT
//     (&D - &V, &t - &V, &it - &V: must be 0x24, -0x18, 0x30 / 0x3C as in the original); writes V and t (t scripted around 0 and 1, NaN), returns AL = 0/1 with junk above;
//   0x004E1160 (sites 0x004E1AC0 / 0x004E1C50: __thiscall-like, 6 stack args, RET 0x18): logs ECX, P1 by value, P2, item+4, 15.0f and &out1 - &V, &out2 - &V; writes out1 / out2;
//   0x004E1620 (site 0x004E1B46, __thiscall, plain RET): logged, random EAX.
// Paths: list null, empty list, items with / without hits, this->0x50 zero / non-zero.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_CheckCollision3.cpp"

namespace {
alignas(16) uint8_t g_cc3Items[6][0x40];
uintptr_t g_cc3LastIt = 0, g_cc3LastV = 0;

uint32_t cc3Float(lab::Rng& r) {
    switch (r.below(10)) {
        case 0: return 0u;
        case 1: return 0x80000000u;
        case 2: return 0x3F800000u;                                   // 1.0
        case 3: return 0x3F800001u;                                   // a hair above 1
        case 4: return 0xB4000000u;                                   // a tiny negative
        case 5: return 0x7FC00000u;                                   // NaN
        default: { const float f = r.f(-0.5f, 1.5f); uint32_t u; memcpy(&u, &f, 4); return u; }
    }
}
void __fastcall CC3_Vf18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    g_cc3LastIt = reinterpret_cast<uintptr_t>(it);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
}
uint32_t __fastcall CC3_Vf21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    g_cc3LastIt = reinterpret_cast<uintptr_t>(it);
    it[0] += 1; it[1] = lab::ret32();
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_cc3Items[(r >> 2) % 6]));
}
uint32_t __fastcall CC3_M0D80(uint32_t* V, uint32_t p0, const uint32_t* D, uint32_t i34, uint32_t i10, uint32_t* t, uint32_t z) {
    const uintptr_t v = reinterpret_cast<uintptr_t>(V);
    g_cc3LastV = v;
    lab::rec(0x004E0D80, nullptr, p0, D[0], D[1], D[2], i34, i10, z, (uint32_t)(reinterpret_cast<uintptr_t>(D) - v), (uint32_t)(reinterpret_cast<uintptr_t>(t) - v),
             (uint32_t)(g_cc3LastIt - v));
    V[0] = cc3Float(lab::g_env.ret); V[1] = lab::ret32(); V[2] = cc3Float(lab::g_env.ret);
    *t = cc3Float(lab::g_env.ret);
    const uint32_t q = lab::ret32();
    return (q & 0xFFFFFF00u) | ((q & 6) ? 1u : 0u);
}
uint32_t __fastcall CC3_M1160(void* self, void*, uint32_t* o1, const uint32_t* p1, uint32_t* o2, uint32_t p2, uint32_t i4, uint32_t f) {
    lab::rec(0x004E1160, self, p1, p1[0], p1[1], p1[2], p2, i4, f, (uint32_t)(reinterpret_cast<uintptr_t>(o1) - g_cc3LastV), (uint32_t)(reinterpret_cast<uintptr_t>(o2) - g_cc3LastV));
    for (int k = 0; k < 3; ++k) { o1[k] = lab::ret32(); o2[k] = lab::ret32(); }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004E19B0, 807, ConstrainedParticleSystem_CheckCollision3) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004E19B0;
    lab::CallMocks cm;
    cm.mock(0x004E0D80, (void*)&CC3_M0D80);
    cm.mock(0x004E1160, (void*)&CC3_M1160);
    cm.mock(0x004E1620, (void*)&lab::MockU32<0x004E1620>::fn);
    cm.sites({0x004E1A62, 0x004E1AC0, 0x004E1B46, 0x004E1BF2, 0x004E1C50});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtList;
    vtList.set(18, (void*)&CC3_Vf18);
    vtList.set(21, (void*)&CC3_Vf21);
    alignas(16) uint8_t self[0x80], world[0x20], list[0x20], parts[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(world, sizeof world);
    sc.add(list, sizeof list);
    sc.add(parts, sizeof parts);
    for (auto& it : g_cc3Items) sc.add(it, sizeof it);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, world, sizeof world);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, parts, sizeof parts);
        for (auto& it : g_cc3Items) lab::fill(c.rng, it, sizeof it);
        lab::putp(list, 0, vtList.slot);
        const uint32_t pb = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(parts));
        memcpy(self + 0x0F, &pb, 4);
        const uint32_t wb = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(world));
        memcpy(self + 0x5D, &wb, 4);
        lab::putp(world, 0x14, c.rng.below(8) == 0 ? nullptr : (void*)list);
        self[0x50] = c.rng.coin() ? 0 : (uint8_t)(c.rng.u32() | 1);
        for (int k = 0; k < 0x30; k += 4) { const float f = c.rng.f(-10.0f, 10.0f); memcpy(parts + 0x104 + k, &f, 4); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ConstrainedParticleSystem_CheckCollision3(self, nullptr); });
    }
}
