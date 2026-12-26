// Differential test: ZItemAmmo_vf006 (0x00478400) against the original code. Both direct callees are mocked (tests/lab/callmock.h):
//   0x00473660  __thiscall(this, stream) -> full EAX whose AL is 0 / 1 / another byte and whose bits 8..31 are junk
//   0x0042BDE0  __thiscall on the stream (stream, int* dest): the mock writes a scripted int into dest (this+0x82) and returns a random full EAX. The original
//               ends with `mov al,1`, so EAX = (that result & 0xFFFFFF00) | 1 on the success path and the 0x00473660 result in full on the other one.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemAmmo_vf006.cpp"

namespace {
uint32_t ZItemAmmo_vf006_alMix() {                                       // AL = 0 / 1 / random byte, bits 8..31 junk
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 3u) == 0 ? 0u : (k & 3u) == 1 ? 1u : ((k >> 8) & 0xFFu);
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __fastcall ZItemAmmo_vf006_M473660(void* self, void*, uint32_t stream) {
    lab::rec(0x00473660, self, stream);
    return ZItemAmmo_vf006_alMix();
}
uint32_t __fastcall ZItemAmmo_vf006_M42BDE0(void* self, void*, void* dest) {
    lab::rec(0x0042BDE0, self, dest);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00478400, 44, ZItemAmmo_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00478400;
    lab::CallMocks cm;
    cm.mock(0x00473660, (void*)&ZItemAmmo_vf006_M473660);
    cm.mock(0x0042BDE0, (void*)&ZItemAmmo_vf006_M42BDE0);
    cm.sites({0x00478409, 0x00478420});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZItemAmmo_vf006(self, nullptr, stream); });
    }
}
