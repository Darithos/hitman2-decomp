// Differential test: FUN_004afbe0 (0x004AFBE0) against the original code. __thiscall(this, stream), RET 4. The stream writer 0x0042BDC0 (__thiscall on the stream, ONE stack argument:
// RET 4) is mocked at its three call sites (0x004AFBF7, 0x004AFC02, 0x004AFC0D); it logs ECX and the value, and returns a full random EAX. EAX = (third result & ~0xFF) | 1 is compared in
// full; the post-state of `this` (flag 0x40 cleared) too.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004afbe0.cpp"

LAB_TEST(0x004AFBE0, 57, FUN_004afbe0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004AFBE0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004AFBF7, 0x004AFC02, 0x004AFC0D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004afbe0(self, nullptr, stream); });
    }
}
