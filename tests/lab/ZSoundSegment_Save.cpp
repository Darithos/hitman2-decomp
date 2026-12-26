// Differential test: ZSoundSegment_Save (0x004A8640, __thiscall, one stack argument = the stream, RET 4) against the original code. The three direct callees
// (ZSaveGame operator<< int 0x0042BDC0 / short 0x0042BD80 / bool 0x0042BE00; each __thiscall on the stream, one stack arg, RET 4) are mocked and log ECX and the value, so
// every field offset, width (zero-extended word / byte) and the call order are compared; the flag clear at this+8 is compared as memory; EAX = AL 1 over the last call's EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSoundSegment_Save.cpp"

LAB_TEST(0x004A8640, 271, ZSoundSegment_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A8640;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x004A8657, 0x004A8665, 0x004A8673, 0x004A8680, 0x004A868D, 0x004A869A, 0x004A86A7, 0x004A86B4, 0x004A86BF,
              0x004A86CD, 0x004A86DB, 0x004A86E9, 0x004A86F7, 0x004A8705, 0x004A8713, 0x004A8723, 0x004A8733, 0x004A8743});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSoundSegment_Save(self, nullptr, stream); });
    }
}
