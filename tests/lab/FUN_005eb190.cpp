// Differential test: FUN_005eb190 (0x005EB190, __thiscall, one pointer argument, RET 4) against the original code.
//  * stream->vf3(0x14) (`call [eax+0xC]`, one stack argument, RET 4 inferred from the original's stack balance) is mocked through a MockVT on the argument object: logs ECX and the argument,
//    random EAX (dead: 0x005EDFB0 overwrites it).
//  * 0x005EDFB0(this, stream) (__thiscall RET 4, 194 bytes; its code writes EAX at 0x005EDFB8 before any return) is mocked at its call site (0x005EB1A4): logs ECX and the argument, returns a
//    random full EAX; the function returns (EAX & 0xFFFFFF00) | 1, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005eb190.cpp"

LAB_TEST(0x005EB190, 32, FUN_005eb190) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005EB190;
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x005EDFB0, (void*)&lab::MockU32<0x005EDFB0, void*>::fn);
    cm.sites({0x005EB1A4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_005eb190(self, nullptr, stream); });
    }
}
