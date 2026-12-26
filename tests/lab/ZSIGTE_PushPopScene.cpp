// Differential test: ZSIGTE_PushPopScene (0x004A2E80, __thiscall, one argument, RET 4) against the original code. The flag's low byte is driven zero / non-zero (upper bytes random);
// global g_pSysInterface (0x006A8C64) is a pointer fixture (lab::SysIf), the three dwords at sys+0x7E4 are random. EAX (0, or the dword at sys+0x7EC) is compared in full.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZSIGTE_PushPopScene.cpp"

LAB_TEST(0x004A2E80, 65, ZSIGTE_PushPopScene) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004A2E80;
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        uint32_t flag = c.rng.u32();
        if (c.rng.coin()) flag &= 0xFFFFFF00u;
        else if ((flag & 0xFFu) == 0) flag |= 1u << (c.rng.below(8));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZSIGTE_PushPopScene(self, nullptr, flag); });
    }
}
