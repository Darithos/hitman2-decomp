// Differential test: ZSPOTLIGHTSQUARE_vf111 (0x00443300) against the original code. Lab v2: the direct call 0x00442CE0 (__thiscall, RET 4 = one stack dword) is mocked; the virtual call
// [vtable+0x1CC] (slot 115, one stack dword = 0x00800020) goes to a lab vtable whose mock returns a random FULL EAX. The mock of 0x00442CE0 sometimes switches the object's vtable
// pointer to a second vtable (slot-115 mock with a different log id): the original re-reads `[esi]` after the call, so the reimplementation must too.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSPOTLIGHTSQUARE_vf111.cpp"

namespace {
void* g_altVT_ZSPOTLIGHTSQUARE_vf111 = nullptr;
uint32_t __fastcall ZSPOTLIGHTSQUARE_vf111_M442CE0(void* self, void*, uint32_t other) {
    lab::rec(0x00442CE0, self, other);
    if (g_altVT_ZSPOTLIGHTSQUARE_vf111 && (lab::ret32() & 1)) lab::putp(self, 0, g_altVT_ZSPOTLIGHTSQUARE_vf111);   // the base method may change the vtable pointer in memory
    return lab::ret32();                                                                                            // ignored by the original
}
}

LAB_TEST(0x00443300, 32, ZSPOTLIGHTSQUARE_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                // RET 4; EAX = result of the virtual call (full register)
    const Fn original = (Fn)0x00443300;
    lab::CallMocks cm;
    cm.mock(0x00442CE0, (void*)&ZSPOTLIGHTSQUARE_vf111_M442CE0);
    cm.sites({0x00443308});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, vt2;
    vt.set(115, (void*)&lab::MockU32<115, uint32_t>::fn);
    vt2.set(115, (void*)&lab::MockU32<1115, uint32_t>::fn);
    g_altVT_ZSPOTLIGHTSQUARE_vf111 = vt2.slot;
    alignas(16) uint8_t obj[2][0x40];                                  // two different `this` objects
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::putp(obj[0], 0, vt.slot);
        lab::putp(obj[1], 0, vt.slot);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t other = c.rng.u32();                            // an opaque pointer-sized argument: only passed through to the mock
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); },
                  [&] { return h2::impl::ZSPOTLIGHTSQUARE_vf111(self, nullptr, (void*)(uintptr_t)other); });
    }
    g_altVT_ZSPOTLIGHTSQUARE_vf111 = nullptr;
}
