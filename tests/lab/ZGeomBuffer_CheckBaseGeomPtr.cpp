// Differential test: ZGeomBuffer_CheckBaseGeomPtr (0x004284C0) against the original code. Both callees are mocked with ECX logged: 0x004285E0 (__thiscall, RET 4, a result) and 0x005AE000
// (__thiscall, plain RET, a result). EAX = (r2 & 0xFFFFFF00) | (r1 < r2) is compared in full (all 32 bits: the upper bits are r2's). r2 is often r1, r1 + 1 or r1 - 1 (the unsigned compare's
// boundary); the first mock sometimes rewrites [this+0x14], which the original RE-READS before the second call (the second mock's logged ECX shows it).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGeomBuffer_CheckBaseGeomPtr.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t g_last = 0;
uint32_t __fastcall M4285E0(void* self, void*, uint32_t a) {
    lab::rec(0x004285E0, self, a);
    const uint32_t r = lab::ret32();
    if (g_self && (lab::ret32() & 1)) lab::put32(g_self, 0x14, lab::ret32());
    g_last = r;
    return r;
}
uint32_t __fastcall M5AE000(void* self, void*) {
    lab::rec(0x005AE000, self);
    switch (lab::ret32() & 3) {
        case 0: return g_last;
        case 1: return g_last + 1u;
        case 2: return g_last - 1u;
        default: return lab::ret32();
    }
}
} // namespace

LAB_TEST(0x004284C0, 37, ZGeomBuffer_CheckBaseGeomPtr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004284C0;
    lab::CallMocks cm;
    cm.mock(0x004285E0, (void*)&M4285E0);
    cm.mock(0x005AE000, (void*)&M5AE000);
    cm.sites({0x004284CC, 0x004284D6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    g_self = self;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t ptr = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ptr); }, [&] { return h2::impl::ZGeomBuffer_CheckBaseGeomPtr(self, nullptr, ptr); });
    }
    g_self = nullptr;
}
