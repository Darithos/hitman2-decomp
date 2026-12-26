// Differential test: ZLIGHT_vf129 (0x00442B60) against the original code. Lab v2: the direct call 0x005BBFA0 is mocked (__thiscall on the object at this+8, two stack args, RET 8; asm pushes
// 0 first, then 0x2000, so the logged arguments must be (0x2000, 0)). The original leaves EAX = the RESULT OF THAT CALL (`or [esi+0x18],9` does not touch EAX), so the mock returns a
// random full 32-bit value and the lab compares all 32 bits of EAX. 0x005BBFA0 writes all of EAX on every path (traced: every path runs `mov eax,edi` at 0x005BBFFB), so the mock is a
// plain returning function. The mock rewrites the flags dword at +0x18 of the light (about half of the time), so a flags read cached before the call (instead of read-modify-written after
// it) is caught.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIGHT_vf129.cpp"

namespace {
uint8_t* g_light = nullptr;
uint32_t __fastcall Light129_SetFlags(void* obj, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005BBFA0, obj, a, b);
    if (lab::ret32() & 1) lab::put32(g_light, 0x18, lab::ret32());
    lab::put32(obj, 0x3C, lab::ret32());                              // like the real setter: it writes the flags of the object it is called on
    return lab::ret32();                                              // random full EAX: it must come back unchanged
}
} // namespace

LAB_TEST(0x00442B60, 24, ZLIGHT_vf129) {
    typedef uint32_t(__thiscall * Fn)(void*);                         // typed as a full uint32_t: all 32 bits of EAX are compared
    const Fn original = (Fn)0x00442B60;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&Light129_SetFlags);
    cm.sites({0x00442B6D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t obj[0x80];
    g_light = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x08, obj);
        if (i % 5 == 0) lab::put32(self, 0x18, 0u);
        if (i % 5 == 1) lab::put32(self, 0x18, 0xFFFFFFFFu);
        if (i % 5 == 2) lab::put32(self, 0x18, 0x00000009u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLIGHT_vf129(self, nullptr); });
    }
}
