// Differential test: ZGeomBuffer_GeomRefToPtr (0x00428470) against the original code. The callee 0x00428400 (__thiscall, RET 4) is mocked at 0x00428475 and returns null or a pointer to one of
// two mock blocks (g_retPtrs); the original reads +0x54 of a non-null result. The log records ECX (= this) and the reference; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGeomBuffer_GeomRefToPtr.cpp"

LAB_TEST(0x00428470, 23, ZGeomBuffer_GeomRefToPtr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00428470;
    lab::CallMocks cm;
    cm.mock(0x00428400, (void*)&lab::MockPtr<0x00428400, uint32_t>::fn);
    cm.sites({0x00428475});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], g1[0x80], g2[0x80];
    lab::g_retPtrs = {nullptr, g1, g2, nullptr};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g1, sizeof g1);
    sc.add(g2, sizeof g2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g1, sizeof g1);
        lab::fill(c.rng, g2, sizeof g2);
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZGeomBuffer_GeomRefToPtr(self, nullptr, ref); });
    }
    lab::g_retPtrs.clear();
}
