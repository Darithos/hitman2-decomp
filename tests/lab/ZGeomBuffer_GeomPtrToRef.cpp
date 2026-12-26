// Differential test: ZGeomBuffer_GeomPtrToRef (0x004283E0) against the original code. The geom pointer is null (EAX = 0, no call) or points at a mock block whose +8 is a random member that
// is passed on. The tail-jump target 0x00428370 (__thiscall, RET 4, writes all of EAX) is mocked at the `jmp` site (0x004283F2); the log records ECX (= this) and the replaced argument; the full
// EAX result is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGeomBuffer_GeomPtrToRef.cpp"

LAB_TEST(0x004283E0, 23, ZGeomBuffer_GeomPtrToRef) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004283E0;
    lab::CallMocks cm;
    cm.mock(0x00428370, (void*)&lab::MockU32<0x00428370, uint32_t>::fn);
    cm.sites({0x004283F2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], geom[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        const uint32_t g = (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)geom;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, g); }, [&] { return h2::impl::ZGeomBuffer_GeomPtrToRef(self, nullptr, g); });
    }
}
