// Differential test: FUN_00416b80 (0x00416B80) against the original code (__thiscall, 1 stack argument, RET 4). Both direct callees are mocked
// at their sites with __fastcall mocks that log ECX and every popped argument: 0x00413E30 (__thiscall, RET 4) at 0x00416B89 and 0x0042BE40
// (__thiscall, RET 8) at 0x00416B9E (its random full EAX is the function's result). Neither mock writes memory: 0x00413E30 serialises this OUT
// (its own callee 0x0042BE40 hands the stream the address of a by-value argument slot), so it does not write the two fields read after it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00416b80.cpp"

LAB_TEST(0x00416B80, 40, FUN_00416b80) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00416B80;
    lab::CallMocks cm;
    cm.mock(0x00413E30, (void*)&lab::MockU32<0x00413E30, uint32_t>::fn);
    cm.mock(0x0042BE40, (void*)&lab::MockU32<0x0042BE40, uint32_t, uint32_t>::fn);
    cm.sites({0x00416B89, 0x00416B9E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x2000];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self + 0x1F80, 0x80);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00416b80(self, nullptr, stream); });
    }
}
