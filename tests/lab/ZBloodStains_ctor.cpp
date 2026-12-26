// Differential test: ZBloodStains_ctor (0x0044DD40). The base constructor 0x0044BFB0 (site 0x0044DD55, __thiscall RET 0xC, 3 stack args) is mocked: it logs this + the three arguments,
// DIRTIES the object (so the ctor's stores after the call are proven by the post-state: a 0x300-byte memset with a scripted byte plus random dwords at the offsets the ctor writes) and
// returns a scripted random EAX (the ctor must return `this`, never that). Object block 0x300 bytes, fully random before each run; random stack arguments.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBloodStains_ctor.cpp"

namespace {
uint32_t __fastcall BaseCtorMock(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x0044BFB0u, self, a, b, c);
    uint8_t* p = static_cast<uint8_t*>(self);
    memset(p, (int)(lab::ret32() & 0xFF), 0x300);
    static const unsigned offs[] = {0x00, 0x18, 0x1C, 0x20, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0xD4, 0xD8, 0x278, 0x27C};
    for (unsigned o : offs) lab::put32(p, o, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044DD40, 132, ZBloodStains_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044DD40;
    lab::CallMocks cm;
    cm.mock(0x0044BFB0, (void*)&BaseCtorMock);
    cm.sites({0x0044DD55});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::ZBloodStains_ctor(self, nullptr, a, b, d); });
    }
}
