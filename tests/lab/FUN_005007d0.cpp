// Differential test: FUN_005007d0 (0x005007D0) against the original code. __thiscall, two stack arguments (RET 8, the first is never read: random here). The DBREAD value reader 0x005C1430
// (__thiscall on the stream, no stack argument) is mocked at both call sites, logs ECX = the DBREAD object and returns random values that must be stored at this+0x72 / this+0x76 (unaligned
// dwords, compared in the post-state); EAX = the second result in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005007d0.cpp"

LAB_TEST(0x005007D0, 33, FUN_005007d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005007D0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x005007DA, 0x005007E4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        void* const geom = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));            // never dereferenced
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geom, stream); }, [&] { return h2::impl::FUN_005007d0(self, nullptr, geom, stream); });
    }
}
