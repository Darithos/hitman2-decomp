// Differential test: FUN_00598c20 (0x00598C20, __thiscall, one stack argument, RET 4) against the original code. Both callees are thiscall RET 4: 0x00598BC0 (header init) and 0x00598BE0
// (the embedded base constructor at this+0x51). Their mocks log ECX and the argument AND write a dword into the receiver (at +0 of their receiver), so the order against the string
// copy is observable. The class-name string at 0x006965F0 is read, not written (address-of immediate, no declaration needed); the copy lands at this+0 (terminator included).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00598c20.cpp"

namespace {
uint32_t __fastcall M598BC0(void* self, void*, uint32_t a) {
    lab::rec(0x00598BC0, self, a);
    *reinterpret_cast<uint32_t*>(self) = lab::ret32();             // overwritten by the string copy afterwards (order is observable)
    return lab::ret32();
}
uint32_t __fastcall M598BE0(void* self, void*, uint32_t a) {
    lab::rec(0x00598BE0, self, a);
    *reinterpret_cast<uint32_t*>(self) = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00598C20, 49, FUN_00598c20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00598C20;
    lab::CallMocks cm;
    cm.mock(0x00598BC0, (void*)&M598BC0);
    cm.mock(0x00598BE0, (void*)&M598BE0);
    cm.sites({0x00598C29, 0x00598C32});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x100];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00598c20(self, nullptr, a); });
    }
}
