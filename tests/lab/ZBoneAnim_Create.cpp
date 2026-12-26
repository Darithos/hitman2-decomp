// Differential test: ZBoneAnim_Create (0x0047B5F0) against the original code. __thiscall, two stack arguments (a1 stored at +0x74, a2 = the string copied to +0x4C), RET 8. Global
// g_pSysInterface (0x006A8C64, pointer fixture lab::SysIf): the engine object [sys+0x98] receives the direct call 0x00424350 (__thiscall, no stack argument, plain RET; mocked at 0x0047B624, the
// mock logs ECX and returns a random value stored at this+0x48). The source string has a random length 0..20 (NUL included in the copy). EAX = the source pointer after the loop, in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoneAnim_Create.cpp"

LAB_TEST(0x0047B5F0, 121, ZBoneAnim_Create) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047B5F0;
    lab::CallMocks cm;
    cm.mock(0x00424350, (void*)&lab::MockU32<0x00424350>::fn);
    cm.sites({0x0047B624});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t src[48];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        sys.fill(c.rng);
        for (int k = 0; k < 48; ++k) if (src[k] == 0) src[k] = 0x41;
        const uint32_t len = c.rng.below(21);
        const uint32_t off = c.rng.below(4);
        src[off + len] = 0;
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = (uint32_t)(uintptr_t)(src + off);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); },
                  [&] { return h2::impl::ZBoneAnim_Create(self, nullptr, a1, a2); });
    }
}
