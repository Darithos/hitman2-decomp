// Differential test: ZMovementGuide::Save (0x00459520) against the original code. __thiscall, one stack argument (RET 4); EAX = (result of the last stream write & 0xFFFFFF00) | 1.
// Every callee is mocked (mock = __fastcall(self, edx, args...) logging ECX and the arguments): 0x004587A0 (base state), 0x0042BDC0 (write dword), 0x0042BE00 (write byte, argument zero-extended),
// 0x0042BE80 (write 12 bytes: the pointer into `this`), 0x00424310 (id lookup on [g_pSysInterface+0x98], 1 arg; RET 4 of its tail target), all with random full results (the real writers return their ECX).
// Global g_pSysInterface (lab::SysIf) is read twice. The byte fields have junk in the upper bits of the neighbouring bytes: the zero-extension is checked through the logged arguments.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZMovementGuide_Save.cpp"

LAB_TEST(0x00459520, 251, ZMovementGuide_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00459520;
    lab::CallMocks cm;
    cm.mock(0x004587A0, (void*)&lab::MockU32<0x004587A0, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00459529, 0x00459537, 0x0045954F, 0x00459557, 0x0045956F, 0x00459577, 0x00459585, 0x00459593, 0x004595A1, 0x004595B1, 0x004595C1, 0x004595CF, 0x004595DF, 0x004595EF, 0x004595FF, 0x0045960F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x4A0], stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMovementGuide_Save(self, nullptr, stream); });
    }
}
