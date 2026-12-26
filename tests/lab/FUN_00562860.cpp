// Differential test: FUN_00562860 (0x00562860, __thiscall, plain RET) against the original code. Global fixture g_pSysInterface (+0x98 = engine object, ECX of the mocked
// 0x00422270 (returns a pointer to a mock object with a MockVT: slot 34 = __thiscall, 2 stack args, writes the caller's one-dword local about half of the time; the mock logs the local BY
// VALUE, its address differs between runs) and of the mocked 0x00424330 (1 stack arg, full EAX)). EAX = the result of 0x00424330 compared in full; no field is written.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00562860.cpp"

namespace {
uint32_t __fastcall zd_M34(void* self, void*, uint32_t a1, uint32_t* out) {
    lab::rec(34, self, a1, *out);
    if (lab::ret32() & 1) *out = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00562860, 68, FUN_00562860) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00562860;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0056286C, 0x0056289D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(34, (void*)&zd_M34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00562860(self, nullptr); });
    }
}
