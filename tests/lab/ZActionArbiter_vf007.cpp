// Differential test: ZActionArbiter_vf007 (0x004633A0) against the original code. Direct calls mocked: 0x0043BC70 (ZGEOM base handler), 0x00422270 (returns the COM object, a mock block
// with a vtable), 0x00424330. Virtual slot 34 of the COM object receives (address of the .data string 0x006864A8, &local): the mock logs the string address and writes a scripted dword
// through the pointer (sometimes nothing, so the local's initial 0 is compared too). Global fixture: 0x006A8C64 (g_pSysInterface) through tests/lab/sysif.h.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZActionArbiter_vf007.cpp"

namespace {
uint32_t __fastcall M34(void* self, void*, const void* name, uint32_t* out) {
    lab::rec(34, self, name);
    const uint32_t r = lab::ret32();
    if (r & 1) *out = lab::ret32();                                        // else: leaves the local untouched
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004633A0, 80, ZActionArbiter_vf007) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004633A0;
    lab::CallMocks cm;
    cm.mock(0x0043BC70, (void*)&lab::MockU32<0x0043BC70>::fn);
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004633A4, 0x004633B4, 0x004633E5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCom;
    vtCom.set(34, (void*)&M34);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t com[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sys.declare(sc);
    lab::g_retPtrs.assign(1, (void*)com);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        sys.fill(c.rng);
        lab::putp(com, 0, vtCom.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionArbiter_vf007(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
