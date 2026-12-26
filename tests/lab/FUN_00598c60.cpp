// Differential test: FUN_00598c60 (0x00598C60, __thiscall, one stack argument, RET 4) against the original code. Both callees are thiscall RET 4: 0x00598BC0 (header init) and 0x00598C20
// (the embedded base constructor at this+0x51). Their mocks log ECX and the argument AND write a dword into the receiver: 0x00598BC0's at +0 (overwritten by the string copy), 0x00598C20's
// at +0x1D7 of its receiver (= this+0x228..0x22B, covering the byte at +0x22A that the function clears afterwards), so the store order is observable. The class-name string at 0x0069660C
// is read, not written (address-of immediate, no declaration needed); the copy lands at this+0 (terminator included).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00598c60.cpp"

namespace {
uint32_t __fastcall M598BC0(void* self, void*, uint32_t a) {
    lab::rec(0x00598BC0, self, a);
    *reinterpret_cast<uint32_t*>(self) = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M598C20(void* self, void*, uint32_t a) {
    lab::rec(0x00598C20, self, a);
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(self) + 0x1D7) = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00598C60, 56, FUN_00598c60) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00598C60;
    lab::CallMocks cm;
    cm.mock(0x00598BC0, (void*)&M598BC0);
    cm.mock(0x00598C20, (void*)&M598C20);
    cm.sites({0x00598C69, 0x00598C72});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x240];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00598c60(self, nullptr, a); });
    }
}
