// Differential test: ZEngineDataBase_DeleteAllGeoms (0x0041FD30) against the original code. Lab v2: the direct calls 0x00425C00 (__thiscall, no args) and
// 0x004029D0 (__cdecl, one arg, the caller pops it) are mocked, the manager's vf127 is a vtable mock. EAX is compared on all four paths; the path that
// never writes EAX returns the caller's EAX on entry (lab::EaxThunk).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_DeleteAllGeoms.cpp"

namespace {
uint32_t __cdecl DeleteAllGeoms_FreeMock(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x0041FD30, 67, ZEngineDataBase_DeleteAllGeoms) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0041FD30);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);           // the manager's destroy method: one stack arg, its result reaches EAX
    lab::CallMocks cm;
    cm.mock(0x00425C00, (void*)&lab::MockU32<0x00425C00>::fn);
    cm.mock(0x004029D0, (void*)&DeleteAllGeoms_FreeMock);
    cm.sites({0x0041FD5B, 0x0041FD61});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB00];
    alignas(16) uint8_t mgr[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::putp(mgr, 0, vt.slot);
        const int mode = i & 3;                                      // bit 0: manager present, bit 1: object at +4 present
        lab::put32(self, 0xAD8, (mode & 1) ? (uint32_t)(uintptr_t)mgr : 0u);
        lab::put32(self, 0x4, (mode & 2) ? (c.rng.u32() | 1u) : 0u);   // never dereferenced: the mocked callees only log it
        const uint32_t k = c.rng.u32();                              // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_DeleteAllGeoms(self, k); });
    }
}
