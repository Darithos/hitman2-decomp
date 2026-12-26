// Differential test: FUN_00408390 (0x00408390, __thiscall, no stack argument, plain RET) against the original code. 0x00409150 (__stdcall, one argument = the ADDRESS 0x00681778, RET 4) is mocked and returns a
// descriptor block {+0 buffer pointer, +8 record array pointer, +0xC count 0..6}; this's slot 32 (0x80, one stack argument, the record's dword at +4 of each 12-byte record) returns an action id 0..19; the state bytes
// at g_pSysInterface + 0xD08 + 5*id are random (sign bit and bit 6 both driven); this+0x1324 is a small buffer offset. Global 0x006A8C64 is a pointer fixture (lab::SysIf). Compared: EAX (0), the buffer
// bytes, the state bytes, the call log.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00408390.cpp"

namespace {
alignas(16) uint8_t g_83S[0x20];
uint32_t __stdcall K83_Desc(uint32_t a) {
    lab::rec(0x00409150, nullptr, a);
    return (uint32_t)(uintptr_t)g_83S;
}
uint32_t __fastcall K83_Id(void* self, void*, uint32_t a) {
    lab::rec(32, self, a);
    return lab::ret32() % 20u;
}
} // namespace

LAB_TEST(0x00408390, 155, FUN_00408390) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00408390;
    lab::CallMocks cm;
    cm.mock(0x00409150, (void*)&K83_Desc);
    cm.sites({0x0040839B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(32, (void*)&K83_Id);
    alignas(16) uint8_t self[0x1340], buf[0x100], recs[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    sc.add(recs, sizeof recs);
    sc.add(g_83S, sizeof g_83S);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, g_83S, sizeof g_83S);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::put32(self, 0x1324, c.rng.below(16));
        lab::putp(g_83S, 0, buf);
        lab::putp(g_83S, 8, recs);
        lab::put32(g_83S, 0xC, c.rng.below(7));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00408390(self, nullptr); });
    }
}
