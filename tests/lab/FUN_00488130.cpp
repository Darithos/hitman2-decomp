// Differential test: FUN_00488130 (0x00488130). __thiscall, no stack argument, plain RET, EAX = this. Two `rep stosd` fills (8 dwords of 0xFFFFFFFF at +0x604, 8 dwords of 0x3F800000 at +0x624)
// are compared through the object block. Global g_pSysInterface (pointer fixture); 0x00422270 (no stack arg) returns the object db; slot 34 (+0x88, 2 stack args) of db is mocked and sometimes stores
// a value into *local.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00488130.cpp"

namespace {
uint32_t __fastcall soe_00488130_M34(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(34, self, a);
    const uint32_t r = lab::ret32();
    if (r & 1) { const uint32_t v = lab::ret32(); std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(b)), &v, 4); }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00488130, 95, FUN_00488130) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00488130;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.sites({0x00488162});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t db[0x40];
    lab::MockVT vt;
    vt.set(34, (void*)&soe_00488130_M34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(db, sizeof db);
    sys.declare(sc);
    lab::g_retPtrs = {db};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, db, sizeof db);
        sys.fill(c.rng);
        lab::putp(db, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_00488130(self, nullptr); });
    }
}
