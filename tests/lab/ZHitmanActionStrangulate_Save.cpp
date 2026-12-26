// Differential test: ZHitmanActionStrangulate_Save (0x00524BB0, __thiscall, one argument, RET 4) against the original code. Three direct calls are mocked as __thiscall with ECX logged:
// 0x0042BDC0 (stream << int, one stack argument, called twice) and 0x00424310 (GeomPtrToRef, ECX = [[g_pSysInterface]+0x98], one stack argument). g_pSysInterface (0x006A8C64) is the ready-made
// SysIf fixture. The returned EAX (the second 0x0042BDC0 call's result) and the call log (receiver of every call, the constant 2, the geom value read from this+0xC and the reference passed on) are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZHitmanActionStrangulate_Save.cpp"

LAB_TEST(0x00524BB0, 51, ZHitmanActionStrangulate_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00524BB0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00524BBC, 0x00524BD1, 0x00524BD9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHitmanActionStrangulate_Save(self, nullptr, stream); });
    }
}
