// Differential test: ZBOXSTDOBJ_vf028 (0x0046AEB0) against the original code. Direct calls mocked: 0x0043D170 (ZGEOM base handler) and 0x00424330 (GeomRefToPtr: returns the mock geometry
// object or null). The object's vf28 is a naked mock that logs ECX AND the EAX it was entered with (= the object pointer) and sometimes returns that EAX unchanged (a callee that does not
// write EAX): the reimplementation must preload EAX like the original and return it. Global fixture: 0x006A8C64 (g_pSysInterface) through tests/lab/sysif.h.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBOXSTDOBJ_vf028.cpp"

namespace {
uint32_t __cdecl H1(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t arg) {
    lab::rec(id, ecxv, eaxIn, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M28() {
    __asm {
        push dword ptr [esp + 4]
        push 28
        push eax
        push ecx
        call H1
        add esp, 16
        ret 4
    }
}
} // namespace

LAB_TEST(0x0046AEB0, 52, ZBOXSTDOBJ_vf028) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0046AEB0;
    lab::CallMocks cm;
    cm.mock(0x0043D170, (void*)&lab::MockU32<0x0043D170, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0046AEB9, 0x0046AECE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtObj;
    vtObj.set(28, (void*)&M28);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs.assign({(void*)obj, (void*)obj, (void*)nullptr});
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vtObj.slot);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZBOXSTDOBJ_vf028(self, nullptr, arg); });
    }
    lab::g_retPtrs.clear();
}
