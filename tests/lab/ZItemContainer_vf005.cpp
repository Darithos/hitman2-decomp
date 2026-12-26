// Differential test: ZItemContainer_vf005 (0x00479320) against the original code. The direct calls 0x004735F0 / 0x0042BFF0 / 0x0042BE00 are mocked (tests/lab/callmock.h).
// The mocks change the container's fields that the original re-reads after each call (+0x88 dword, +0x8C byte) and return full random 32-bit values, so a version
// that reads a field too early, widens the byte, or returns a bool/AL-only result differs.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf005.cpp"

namespace {
uint8_t* g_cont = nullptr;
uint32_t __fastcall M4735F0(void* self, void*, uint32_t a) {                // this = container
    lab::rec(0x004735F0, self, a);
    if (lab::ret32() & 1) lab::put32(self, 0x88, lab::ret32());
    if (lab::ret32() & 1) lab::put32(self, 0x8C, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M42BFF0(void* self, void*, uint32_t a) {                // this = stream
    lab::rec(0x0042BFF0, self, a);
    if (lab::ret32() & 1) lab::put32(g_cont, 0x8C, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x00479320, 51, ZItemContainer_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00479320;
    alignas(16) uint8_t cont[0x100], stream[0x40];
    g_cont = cont;
    lab::CallMocks cm;
    cm.mock(0x004735F0, (void*)&M4735F0);
    cm.mock(0x0042BFF0, (void*)&M42BFF0);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);   // __thiscall callee, 1 stack arg, full random EAX
    cm.sites({0x00479329, 0x00479337, 0x00479347});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(cont, sizeof cont);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, cont, sizeof cont);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(cont, stream); }, [&] { return h2::impl::ZItemContainer_vf005(cont, nullptr, stream); });
    }
}
