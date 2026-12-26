// Differential test: ZItemTemplateWeapon_vf006 (0x004754E0) against the original code. The five direct callees are mocked (tests/lab/callmock.h) and return random
// full 32-bit values: EAX at the RET is (last 0x0042BDE0 result & 0xFFFFFF00) | 1 and the lab compares all 32 bits. Here the stream calls receive ADDRESSES inside
// the object (this+0xF3, +0x117, +0x123, +0x127); the mocks (the real ones write through them) sometimes scribble over the pointed-to fields, which must show up in the
// post-state identically.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf006.cpp"

namespace {

void scribble(uint32_t p) {                                              // like the real operator>>: writes into the field it was given (a float / an int)
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, lab::ret32());
}
uint32_t __fastcall M472C40(void* self, void*, uint32_t load) { lab::rec(0x00472C40, self, load); return lab::ret32(); }
uint32_t __fastcall M42BEE0(void* self, void*, uint32_t p)    { lab::rec(0x0042BEE0, self, p); scribble(p); return lab::ret32(); }
uint32_t __fastcall M42BEA0(void* self, void*, uint32_t p)    { lab::rec(0x0042BEA0, self, p); scribble(p); return lab::ret32(); }
uint32_t __fastcall M42BDE0(void* self, void*, uint32_t p)    { lab::rec(0x0042BDE0, self, p); scribble(p); return lab::ret32(); }

} // namespace

LAB_TEST(0x004754E0, 77, ZItemTemplateWeapon_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004754E0;
    lab::CallMocks cm;
    cm.mock(0x00472C40, (void*)&M472C40);
    cm.mock(0x0042BEE0, (void*)&M42BEE0);
    cm.mock(0x0042BEA0, (void*)&M42BEA0);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.sites({0x004754E9, 0x004754F7, 0x00475505, 0x00475513, 0x00475521});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t load[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(load, sizeof load);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, load, sizeof load);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, load); }, [&] { return h2::impl::ZItemTemplateWeapon_vf006(self, nullptr, load); });
    }
}
