// Differential test: CGeometryToggle_Save (0x004D4A60) against the original code. __thiscall, RET 4; AL = 1, bits 8..31 = the EAX of the last call.
// Mocked callees (Lab v2): 0x0042BFF0 write-through-pointer __thiscall(stream, POINTER) RET 4 (sites 004D4A77, 004D4A85); 0x0042BE00 write-a-byte-value
// __thiscall(stream, VALUE) RET 4 (site 004D4A95). They log the stream and the argument and return a random full EAX, so bits 8..31 of the result are compared.
// The byte at this+0x1CC is driven through 0, 0xFF and random values (zero-extension of `mov dl,[..]` after `xor edx,edx`).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CGeometryToggle_Save.cpp"

namespace {
uint32_t __fastcall MockP(void* self, void*, uint32_t p) {
    lab::rec(0x0042BFF0, self, p);
    return lab::ret32();
}
uint32_t __fastcall MockV(void* self, void*, uint32_t v) {
    lab::rec(0x0042BE00, self, v);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D4A60, 65, CGeometryToggle_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D4A60;
    lab::CallMocks cm;
    cm.mock(0x0042BFF0, (void*)&MockP);
    cm.mock(0x0042BE00, (void*)&MockV);
    cm.sites({0x004D4A77, 0x004D4A85, 0x004D4A95});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t strm[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        if ((i % 7) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        if ((i % 11) == 0) lab::put32(self, 8, 0u);
        if ((i % 5) == 0) self[0x1CC] = 0;
        if ((i % 5) == 1) self[0x1CC] = 0xFF;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); },
                  [&] { return h2::impl::CGeometryToggle_Save(self, nullptr, strm); });
    }
}
