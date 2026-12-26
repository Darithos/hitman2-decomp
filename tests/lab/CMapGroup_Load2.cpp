// Differential test: CMapGroup_Load2 (0x005431E0, plain RET, thiscall without arguments). Virtual slot 27 of this (stored vtable 0x0065B4E0, no arguments, result dead) and slot 34 of the scene com
// object (name pointer + address of the 4-byte local, writes ONE dword through the pointer, result dead) are mocked; the direct callees 0x00422270 (site 0x005431F2, returns the com object from
// g_retPtrs), 0x0040D7D0 (site 0x00543217, ECX = the local's value) and 0x0053FD20 (site 0x0054321E, ECX = the previous result, its result is the function's full EAX) are MockU32/MockPtr with no
// stack argument. Global fixture: g_pSysInterface 0x006A8C64 (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CMapGroup_Load2.cpp"

namespace {
uint32_t __fastcall soi_31e0_V34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    const uint32_t r = lab::ret32();
    *out = (r % 3 == 0) ? 0u : lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005431E0, 69, CMapGroup_Load2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005431E0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x0040D7D0, (void*)&lab::MockU32<0x0040D7D0>::fn);
    cm.mock(0x0053FD20, (void*)&lab::MockU32<0x0053FD20>::fn);
    cm.sites({0x005431F2, 0x00543217, 0x0054321E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtCom;
    vtSelf.set(27, (void*)&lab::MockU32<27>::fn);
    vtCom.set(34, (void*)&soi_31e0_V34);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t com[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sys.declare(sc);
    lab::g_retPtrs = {com};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(com, 0, vtCom.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CMapGroup_Load2(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
