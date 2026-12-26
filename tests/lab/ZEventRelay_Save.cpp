// Differential test: ZEventRelay_Save (0x004D4EB0) against the original code. __thiscall, RET 4; AL = 1, bits 8..31 = the EAX of the last call.
// Mocked callees (Lab v2), all __thiscall(stream, VALUE) RET 4: 0x0042BD80 (sites 004D4EC5, 004D4ED3; word values zero-extended), 0x0042BDC0 (site 004D4EDE; dword value),
// 0x0042BE00 (site 004D4EEB; byte value zero-extended). They log the stream and the argument and return a random full EAX, so bits 8..31 of the result are compared.
// The fields at this+0x72 / +0x74 / +0x7C are driven through 0 and the all-ones values (zero extension), +0x8 through all-ones / zero (AND mask 0xFFFFFFBF).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZEventRelay_Save.cpp"

namespace {
uint32_t __fastcall MockW(void* self, void*, uint32_t v) {
    lab::rec(0x0042BD80, self, v);
    return lab::ret32();
}
uint32_t __fastcall MockD(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v);
    return lab::ret32();
}
uint32_t __fastcall MockB(void* self, void*, uint32_t v) {
    lab::rec(0x0042BE00, self, v);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D4EB0, 71, ZEventRelay_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D4EB0;
    lab::CallMocks cm;
    cm.mock(0x0042BD80, (void*)&MockW);
    cm.mock(0x0042BDC0, (void*)&MockD);
    cm.mock(0x0042BE00, (void*)&MockB);
    cm.sites({0x004D4EC5, 0x004D4ED3, 0x004D4EDE, 0x004D4EEB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t strm[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        if ((i % 7) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        if ((i % 11) == 0) lab::put32(self, 8, 0u);
        if ((i % 5) == 0) { self[0x72] = self[0x73] = self[0x74] = self[0x75] = 0xFF; self[0x7C] = 0xFF; }
        if ((i % 5) == 1) { self[0x72] = self[0x73] = self[0x74] = self[0x75] = 0; self[0x7C] = 0; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); },
                  [&] { return h2::impl::ZEventRelay_Save(self, nullptr, strm); });
    }
}
