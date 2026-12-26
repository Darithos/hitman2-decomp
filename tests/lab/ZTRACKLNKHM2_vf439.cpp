// Differential test: ZTRACKLNKHM2_vf439 (0x0050D290) against the original code. Mocks:
//   this.vf009 ([eax+0x24], no stack args)  random EAX that becomes the second argument of the next call; it also OVERWRITES this+0x6E sometimes (the original reads that field AFTER the
//               vf009 call, so a version that reads it before is caught)
//   0x0050D1F0  __thiscall(this, a, b), RET 8: logs this and both arguments (a = the dword at this+0x6E, b = the vf009 result), random EAX the caller discards
//   stream.vf006 ([edx+0x18], 2 stack args: ptr, byte count): MockBytesIn writes scripted bytes at this+0x73 (the post-state shows a wrong pointer)
//   0x0042BE20  stream >> bool*, __thiscall(stream, ptr), RET 4, random full EAX whose upper 24 bits the original returns
// EAX is compared in all 32 bits; the post-state covers this+8 (flag bit) and the bytes written through the pointers.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf439.cpp"

namespace {
uint32_t __fastcall M9(void* self, void*) {
    lab::rec(9, self);
    if (lab::ret32() & 1) lab::put32(self, 0x6E, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M50D1F0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x0050D1F0, self, a, b);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050D290, 60, ZTRACKLNKHM2_vf439) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0050D290;
    lab::MockVT vtSelf, vtStream;
    vtSelf.set(9, (void*)&M9);
    vtStream.set(6, (void*)&lab::MockBytesIn<6>::fn);
    lab::CallMocks cm;
    cm.mock(0x0050D1F0, (void*)&M50D1F0);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.sites({0x0050D2A4, 0x0050D2C0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(stream, 0, vtStream.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZTRACKLNKHM2_vf439(self, nullptr, stream); });
    }
}
