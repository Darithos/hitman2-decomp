// Differential test: ZLIST_vf000 (0x004454C0) against the original code. The three callees (all __thiscall, ECX = this->0x08) are mocked:
//   0x005BBCE0 (3 stack args), 0x005BA9B0 (pointer to a 12-byte vector: the mock logs the 3 dwords it finds and then overwrites all 12 bytes, as the real callee may),
//   0x005BBCC0 (1 stack arg, its result is the function's EAX). The first two sometimes rewrite this->0x08, so the test fails if ECX is not re-read before each call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_vf000.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];

void mutate() {
    const uint32_t m = lab::ret32();
    if ((m & 3) == 0) lab::put32(g_self, 0x08, lab::ret32());
}

uint32_t __fastcall M5BBCE0(void* self, void*, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(0x005BBCE0, self, a, b, c3);
    mutate();
    return lab::ret32();
}
uint32_t __fastcall M5BA9B0(void* self, void*, uint32_t* v) {
    lab::rec(0x005BA9B0, self, v[0], v[1], v[2]);          // what the original put in its 12-byte local (the address itself differs per side)
    mutate();
    v[0] = lab::ret32(); v[1] = lab::ret32(); v[2] = lab::ret32();      // the callee may write the whole vector
    return lab::ret32();
}
uint32_t __fastcall M5BBCC0(void* self, void*, uint32_t a) {
    lab::rec(0x005BBCC0, self, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004454C0, 72, ZLIST_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004454C0;
    lab::CallMocks cm;
    cm.mock(0x005BBCE0, (void*)&M5BBCE0);
    cm.mock(0x005BA9B0, (void*)&M5BA9B0);
    cm.mock(0x005BBCC0, (void*)&M5BBCC0);
    cm.sites({0x004454CF, 0x004454F4, 0x004454FE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        if (c.rng.below(8) == 0) lab::put32(g_self, 0x08, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self); }, [&] { return h2::impl::ZLIST_vf000(g_self, nullptr); });
    }
}
