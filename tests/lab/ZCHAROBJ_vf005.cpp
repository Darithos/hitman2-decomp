// Differential test: ZCHAROBJ_vf005 (0x004BAE70) against the original code. Direct calls mocked (all __thiscall, 1 stack arg, RET 4): 0x004B98F0 (base save, AL = 0/1 with random
// upper bits), 0x00424310 (GeomPtrToRef, ECX = the engine object of g_pSysInterface), 0x0042BDC0 x4 and 0x0042BF00 x2 (stream writers, full scripted EAX: the original's `mov al,1`
// keeps bits 8..31 of the LAST call's result). Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf. The string pointer this->0x9C is null in about half of the cases
// (then 0x006A537C, the address of a global, is passed).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCHAROBJ_vf005.cpp"

LAB_TEST(0x004BAE70, 140, ZCHAROBJ_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BAE70;
    lab::CallMocks cm;
    cm.mock(0x004B98F0, (void*)&lab::MockBool<0x004B98F0, void*>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.sites({0x004BAE79, 0x004BAE9B, 0x004BAEAB, 0x004BAEB3, 0x004BAEC1, 0x004BAECC, 0x004BAEDF, 0x004BAEF0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t stream[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        if (c.rng.coin()) lab::put32(self, 0x9C, 0);                                   // the default-string path
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZCHAROBJ_vf005(self, nullptr, stream); });
    }
}
