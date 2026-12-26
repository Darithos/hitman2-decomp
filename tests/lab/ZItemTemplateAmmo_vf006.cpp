// Differential test: ZItemTemplateAmmo_vf006 (0x00478A40) against the original code. Direct calls 0x00472C40 / 0x0042BDE0 are mocked (callmock.h),
// the stream's virtual slot 6 is a vtable mock whose result reaches EAX (the original ends in `mov al,1` on top of it).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateAmmo_vf006.cpp"

// ZLoadGame::operator>>(uint32_t*): the mock "reads" a value into the field AND scribbles over the two dwords in front of it, which are the pool pointer / size
// fields the original reads right afterwards (proves they are read after the call, not before).
static uint32_t __fastcall M0042BDE0(void* self, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, self, p);
    p[0] = lab::ret32();
    if (lab::ret32() & 1) p[-1] = lab::ret32();
    if (lab::ret32() & 1) p[-2] = lab::ret32();
    return lab::ret32();
}

LAB_TEST(0x00478A40, 97, ZItemTemplateAmmo_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00478A40;
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockU32<6, uint32_t, uint32_t>::fn);                 // stream.vf6(ptr, bytes): result decides EAX bits 8..31
    lab::CallMocks cm;
    cm.mock(0x00472C40, (void*)&lab::MockU32<0x00472C40, uint32_t>::fn);        // base-class part: thiscall, 1 stack arg
    cm.mock(0x0042BDE0, (void*)&M0042BDE0);                                      // ZLoadGame::operator>>: thiscall, 1 stack arg (pointer to the field)
    cm.sites({0x00478A49, 0x00478A57, 0x00478A7D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        if (c.rng.below(8) == 0) lab::put32(self, 0x9C, 0);                      // empty pools
        if (c.rng.below(8) == 0) lab::put32(self, 0xA8, 0);
        if (c.rng.below(8) == 0) lab::put32(self, 0xA8, 0x40000000u + c.rng.below(4));   // << 2 wraps
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZItemTemplateAmmo_vf006(self, nullptr, stream); });
    }
}
