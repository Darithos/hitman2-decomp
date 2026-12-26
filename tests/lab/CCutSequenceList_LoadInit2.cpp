// Differential test: CCutSequenceList_LoadInit2 (0x00490850, __thiscall, plain RET) against the original code. Global fixture g_pSysInterface (+0x98 = engine object, ECX of the mocked
// 0x00422270 (returns a pointer to a mock object with a MockVT: slot 34 = __thiscall, 2 stack args, writes the caller's one-dword local about half of the time; the mock logs the local BY
// VALUE, its address differs between runs) and of the mocked 0x00424330 (1 stack arg, full EAX)). EAX = the result of 0x00424330 compared in full; this+0x154 is the output.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequenceList_LoadInit2.cpp"

namespace {
uint32_t __fastcall l2_M34(void* self, void*, uint32_t a1, uint32_t* out) {
    lab::rec(34, self, a1, *out);
    if (lab::ret32() & 1) *out = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00490850, 78, CCutSequenceList_LoadInit2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00490850;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0049085F, 0x00490890});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(34, (void*)&l2_M34);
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CCutSequenceList_LoadInit2(self, nullptr); });
    }
}
