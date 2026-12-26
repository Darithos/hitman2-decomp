// Differential test: ZPlayer_vf005 (0x0045BA30) against the original code. Lab v2: every call is mocked: the base save 0x00480790 (AL = 0 a quarter of the time with random upper EAX bits, the
// original returns the whole value then), the four `operator<<` functions 0x0042BDC0 / 0x0042BE00 / 0x0042BE80 / 0x0042BEC0 (random EAX each; the function must return the LAST one with its
// low byte replaced by 1; the log shows the value / pointer argument of each, so a wrong offset, width or order is caught) and the children's virtual slot 13 (self + stream logged).
// The child array at this+0x9BD holds null or one of six mock objects; the count at this+0x9B5 (odd offset) is 0, 1, 2, ... 31 and the slot-13 mock sometimes CHANGES the count and the
// array entries behind the loop (the loop re-reads both after every call). The stream argument is a random value (the mocks only log it).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall MBase(void* self, void*, uint32_t stream) {
    lab::rec(0x00480790u, self, stream);
    const uint32_t r = lab::ret32();
    return ((r >> 8) % 4 == 0) ? (r & 0xFFFFFF00u) : ((r & 0xFFFFFF00u) | (1u + (r % 255u)));
}
uint32_t __fastcall M13(void* self, void*, uint32_t stream) {
    lab::rec(13u, self, stream);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(g_self, 0x9B5, (r >> 8) % 12u);               // count changed behind the loop (to 0..11, also below the index)
    if ((r & 7) == 1) lab::put32(g_self, 0x9BD + 4 * ((r >> 8) % 12u), 0u);    // an upcoming entry cleared
    return r;
}
} // namespace

LAB_TEST(0x0045BA30, 498, ZPlayer_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                         // RET 4
    const Fn original = (Fn)0x0045BA30;
    lab::CallMocks cm;
    cm.mock(0x00480790, (void*)&MBase);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BEC0, (void*)&lab::MockU32<0x0042BEC0, uint32_t>::fn);
    cm.sites({0x0045BA3B, 0x0045BA54, 0x0045BA62, 0x0045BA72, 0x0045BA80, 0x0045BA8E, 0x0045BA9C, 0x0045BAAA, 0x0045BAB8, 0x0045BAC6, 0x0045BAD4, 0x0045BAE2, 0x0045BAF0, 0x0045BB00,
              0x0045BB12, 0x0045BB20, 0x0045BB2E, 0x0045BB3C, 0x0045BB4C, 0x0045BB5C, 0x0045BB6C, 0x0045BB7C, 0x0045BB8A, 0x0045BB98, 0x0045BBA6, 0x0045BBB4, 0x0045BBC2, 0x0045BBD0, 0x0045BC14});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(13, (void*)&M13);
    alignas(16) static uint8_t selfBlk[0xB60];
    alignas(16) static uint8_t objs[6][0x20];
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    for (auto& o : objs) sc.add(o, sizeof o);
    g_self = selfBlk;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        uint32_t count;
        switch (c.rng.below(6)) {
            case 0: count = 0; break;
            case 1: count = 1; break;
            case 2: count = 2; break;
            case 3: count = 31; break;
            default: count = c.rng.below(32); break;
        }
        lab::put32(selfBlk, 0x9B5, count);
        for (uint32_t k = 0; k < 31; ++k) lab::putp(selfBlk, 0x9BD + 4 * k, (c.rng.below(4) == 0) ? nullptr : (void*)objs[c.rng.below(6)]);
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(selfBlk, stream); }, [&] { return h2::impl::ZPlayer_vf005(selfBlk, nullptr, (void*)(uintptr_t)stream); });
    }
}
