// Differential test: ZInstance_vf005 (0x004423A0, save) against the original code. Two direct calls are mocked: 0x0043F0B0(this, stream) (__thiscall, RET 4; it sometimes rewrites this[+0x5C],
// which the original reads only AFTER the call) and 0x0042BDC0(stream, value) (ZSaveGame::operator<<(int), __thiscall on the stream, RET 4). The original ends with `mov al, 1`, so EAX is
// (scripted result of the second call & 0xFFFFFF00) | 1; the lab compares all 32 bits. The logged argument of 0x0042BDC0 is the value of this[+0x5C].
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZInstance_vf005.cpp"

namespace {
uint32_t __fastcall Mock_43F0B0(void* self, void*, uint32_t stream) {
    lab::rec(0x0043F0B0, self, stream);
    const uint32_t r = lab::ret32();
    if (r & 1u) lab::put32(self, 0x5C, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004423A0, 32, ZInstance_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004423A0;
    lab::CallMocks cm;
    cm.mock(0x0043F0B0, (void*)&Mock_43F0B0);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004423A9, 0x004423B4});                                              // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZInstance_vf005(self, nullptr, stream); });
    }
}
