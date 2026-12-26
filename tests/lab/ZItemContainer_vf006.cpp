// Differential test: ZItemContainer_vf006 (0x00479360) against the original code. The direct calls 0x00473660 / 0x0042C010 / 0x0042BE20 are mocked (tests/lab/callmock.h).
// The first mock changes the container's +0x88 field, which the original re-reads after that call; every mock returns a full random 32-bit value so the
// "low byte forced to 1, upper bytes from the last call" result is compared bit for bit.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf006.cpp"

namespace {
uint32_t __fastcall M473660(void* self, void*, uint32_t a) {                // this = container
    lab::rec(0x00473660, self, a);
    if (lab::ret32() & 1) lab::put32(self, 0x88, lab::ret32());
    if (lab::ret32() & 1) lab::put32(self, 0x8C, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x00479360, 49, ZItemContainer_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00479360;
    alignas(16) uint8_t cont[0x100], stream[0x40];
    lab::CallMocks cm;
    cm.mock(0x00473660, (void*)&M473660);
    cm.mock(0x0042C010, (void*)&lab::MockU32<0x0042C010, uint32_t>::fn);   // __thiscall on the stream, 1 stack arg (the +0x88 dword)
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);   // __thiscall on the stream, 1 stack arg (this + 0x8C), full random EAX
    cm.sites({0x00479369, 0x00479377, 0x00479385});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(cont, sizeof cont);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, cont, sizeof cont);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(cont, stream); }, [&] { return h2::impl::ZItemContainer_vf006(cont, nullptr, stream); });
    }
}
