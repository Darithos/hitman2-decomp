// Differential test: ZHM2MovementGuide_Save (0x0052C3B0, __thiscall, one stack argument, RET 4) against the original code. Base Save 0x00459520 (site 0x0052C3B9, RET 4, ECX = this),
// five byte writes 0x0042BE00 (sites 0x0052C3C9, 3D9, 3E9, 3F9, 409; ECX = stream, argument = the zero-extended byte) and the dword write 0x0042BDC0 (site 0x0052C417). All mocked, random
// results; EAX = (result of the last write & 0xFFFFFF00) | 1 is compared in full. The guide's bytes are random with 0 / 0xFF / high-bit values driven (zero extension).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZHM2MovementGuide_Save.cpp"

LAB_TEST(0x0052C3B0, 115, ZHM2MovementGuide_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0052C3B0;
    lab::CallMocks cm;
    cm.mock(0x00459520, (void*)&lab::MockU32<0x00459520, void*>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0052C3B9, 0x0052C3C9, 0x0052C3D9, 0x0052C3E9, 0x0052C3F9, 0x0052C409, 0x0052C417});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x500];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        static const unsigned offs[5] = {0x48E, 0x48F, 0x498, 0x499, 0x49A};
        for (unsigned o : offs) {
            const uint32_t k = c.rng.below(4);
            if (k == 0) self[o] = 0;
            else if (k == 1) self[o] = 0xFF;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2MovementGuide_Save(self, nullptr, stream); });
    }
}
