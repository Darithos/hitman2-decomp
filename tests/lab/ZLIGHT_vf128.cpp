// Differential test: ZLIGHT_vf128 (0x00442B40) against the original code. Lab v2: the direct call 0x005BBFA0 is mocked (__thiscall on the object at this+8, two stack args, RET 8; asm pushes
// 0x2000 first, then 0, so the logged arguments must be (0, 0x2000)). The original leaves EAX = the new flags dword (`mov eax,[esi+0x18]; and eax,~1; or eax,8; mov [esi+0x18],eax`), the
// callee's result is overwritten: the lab compares all 32 bits of EAX. The mock rewrites the flags dword at +0x18 of the light (about half of the time), so a flags read cached before the
// call (instead of re-read after it) is caught.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIGHT_vf128.cpp"

namespace {
uint8_t* g_light = nullptr;
uint32_t __fastcall Light128_SetFlags(void* obj, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005BBFA0, obj, a, b);
    if (lab::ret32() & 1) lab::put32(g_light, 0x18, lab::ret32());
    lab::put32(obj, 0x3C, lab::ret32());                              // like the real setter: it writes the flags of the object it is called on
    return lab::ret32();                                              // random, but it must NOT reach EAX
}
} // namespace

LAB_TEST(0x00442B40, 32, ZLIGHT_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);                         // typed as a full uint32_t: all 32 bits of EAX are compared
    const Fn original = (Fn)0x00442B40;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&Light128_SetFlags);
    cm.sites({0x00442B4D});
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
        if (i % 5 == 0) lab::put32(self, 0x18, 0xFFFFFFFFu);          // all bits set: the clear of bit 0 and the set of bit 3 are both visible
        if (i % 5 == 1) lab::put32(self, 0x18, 0u);
        if (i % 5 == 2) lab::put32(self, 0x18, 0x00000008u);
        if (i % 5 == 3) lab::put32(self, 0x18, 0x00000001u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLIGHT_vf128(self, nullptr); });
    }
}
