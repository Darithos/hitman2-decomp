// Differential test: FUN_00413200 (0x00413200) against the original code. Scalar-deleting destructor: body call 0x00413220 (thiscall, RET 0, mocked),
// 0x004029D0 (cdecl, one argument, mocked) when bit 0 of the flag argument is set; EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00413200.cpp"

namespace {
uint32_t __cdecl M4029D0(uint32_t a) {                    // cdecl, plain RET, reads no ECX
    lab::rec(0x004029D0, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00413200, 30, FUN_00413200) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00413200;
    lab::CallMocks cm;
    cm.mock(0x00413220, (void*)&lab::MockU32<0x00413220>::fn);     // __thiscall, RET 0 (reads ECX), returns EAX (dead in the caller)
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x00413203, 0x00413210});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();                         // bit 0 of the low byte decides; the other bits are noise
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_00413200(self, nullptr, flags); });
    }
}
