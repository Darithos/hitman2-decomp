// Differential test: ZLoadGame_op5_0042C0E0 (0x0042C0E0) against the original code. Direct calls mocked: 0x0042BDE0 (reads a dword into the local through the pointer argument) and
// 0x00424330 (GeomRefToPtr on the helper object). Global fixture: 0x006A8C64 (g_pSysInterface) through tests/lab/sysif.h; the helper object is the one stored at sysif+0x98.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZLoadGame_op5_0042C0E0.cpp"

namespace {
uint32_t __fastcall M_BDE0(void* self, void*, uint32_t* out) {            // __thiscall, 1 stack arg: writes the scripted dword into the caller's local
    lab::rec(0x0042BDE0, self);
    *out = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042C0E0, 49, ZLoadGame_op5_0042C0E0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042C0E0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&M_BDE0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0042C0E9, 0x0042C0FF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], dst[0x10];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dst, sizeof dst);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dst, sizeof dst);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZLoadGame_op5_0042C0E0(self, nullptr, dst); });
    }
}
