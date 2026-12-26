// Differential test: CActionController_Init (0x00488CD0). __thiscall, two (unused) stack arguments, RET 8. Global g_pSysInterface (pointer fixture); direct call 0x00422270 (no stack arg) is mocked
// and returns the object `db`; slot 34 (+0x88) of db is a NAKED mock (2 stack args) that sometimes returns without writing EAX / only AL / all of EAX and sometimes stores a value into *local
// (callee-EAX rule: EAX at the call = db). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CActionController_Init.cpp"

namespace {
uint32_t __cdecl soe_00488CD0_H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(34, self, a, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) { const uint32_t v = lab::ret32(); std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(b)), &v, 4); }
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void soe_00488CD0_M34() { __asm { push dword ptr [esp + 8]
                                                   push dword ptr [esp + 8]
                                                   push ecx
                                                   push eax
                                                   call soe_00488CD0_H
                                                   add  esp, 16
                                                   ret  8 } }
} // namespace

LAB_TEST(0x00488CD0, 67, CActionController_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00488CD0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.sites({0x00488CDF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t db[0x40];
    lab::MockVT vt;
    vt.set(34, (void*)&soe_00488CD0_M34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(db, sizeof db);
    sys.declare(sc);
    lab::g_retPtrs = {db};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, db, sizeof db);
        sys.fill(c.rng);
        lab::putp(db, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CActionController_Init(self, nullptr, a1, a2); });
    }
}
