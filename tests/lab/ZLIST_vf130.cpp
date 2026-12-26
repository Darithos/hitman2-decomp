// Differential test: ZLIST_vf130 (0x00445330) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object, only passed on). The direct call
// 0x00424310 (__thiscall, 1 stack arg) is mocked: it logs ECX = the helper and the argument, returns a full random EAX and 1/4 of the time switches this's vtable pointer to a second table:
// the original read the vtable BEFORE the call (EDI), so the slot-131 method of the FIRST table must still be called (the two tables log different slot ids). The virtual method (RET 4,
// argument = the helper result) returns a full random EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLIST_vf130.cpp"

namespace {
uint8_t* g_self = nullptr;
lab::MockVT* g_vtB = nullptr;
uint32_t __fastcall MockGeomPtrToRef(void* ecx, void*, void* p) {
    lab::rec(0x00424310, ecx, p);
    if ((lab::ret32() & 3) == 0) lab::putp(g_self, 0, g_vtB->slot);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00445330, 42, ZLIST_vf130) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00445330;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&MockGeomPtrToRef);
    cm.sites({0x00445347});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    g_self = self;
    lab::MockVT vtA, vtB;
    g_vtB = &vtB;
    vtA.set(131, (void*)&lab::MockU32<131, uint32_t>::fn);
    vtB.set(131, (void*)&lab::MockU32<1131, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vtA.slot);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (void*)(uintptr_t)arg); }, [&] { return h2::impl::ZLIST_vf130(self, nullptr, (void*)(uintptr_t)arg); });
    }
    g_self = nullptr;
    g_vtB = nullptr;
}
