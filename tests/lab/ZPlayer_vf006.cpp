// Differential test: ZPlayer_vf006 (0x0045BC30) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, pointer).
// Mocked: the direct callees 0x00480830 (base loader, AL = 0/1 with junk upper bits) and the stream readers 0x0042BDE0/BE20/BEA0/BEE0 (__thiscall, 1 arg, result ignored by the function),
// the virtual calls this.vf380() and obj.vf14(stream). The sys pointer either points at a separate block or ALIASES this+0xAD6-0x38 (so that sys+0x38 == this+0xAD6: the store is skipped).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf006.cpp"

LAB_TEST(0x0045BC30, 542, ZPlayer_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0045BC30;
    lab::CallMocks cm;
    cm.mock(0x00480830, (void*)&lab::MockBool<0x00480830, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, void*>::fn);
    cm.mock(0x0042BEA0, (void*)&lab::MockU32<0x0042BEA0, void*>::fn);
    cm.mock(0x0042BEE0, (void*)&lab::MockU32<0x0042BEE0, void*>::fn);
    cm.sites({0x0045BC39, 0x0045BC52, 0x0045BC60, 0x0045BC6E, 0x0045BC7C, 0x0045BC8A, 0x0045BC98, 0x0045BCA6, 0x0045BCB4, 0x0045BCC2, 0x0045BCD0, 0x0045BCDE, 0x0045BCEC,
              0x0045BCFA, 0x0045BD0C, 0x0045BD1A, 0x0045BD28, 0x0045BD36, 0x0045BD44, 0x0045BD52, 0x0045BD60, 0x0045BD6E, 0x0045BD7C, 0x0045BD8A, 0x0045BD98, 0x0045BDA6,
              0x0045BDB4, 0x0045BDC2, 0x0045BE28});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t arena[0x1000];          // this lives at arena+0 (size 0xC00)
    alignas(16) uint8_t sysBlk[0x100];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t objs[8][0x40];
    lab::MockVT vt, ovt;
    vt.set(380, (void*)&lab::MockU32<380>::fn);
    ovt.set(14, (void*)&lab::MockU32<14, void*>::fn);
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(sysBlk, sizeof sysBlk);
    sc.add(stream, sizeof stream);
    for (auto& o : objs) sc.add(o, sizeof o);
    sc.globalPtr(0x006A8C64, sysBlk, 0);
    uint8_t* const self = arena;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, sysBlk, sizeof sysBlk);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, ovt.slot); }
        const uint32_t cnt = c.rng.u32() % 8;               // 0..7 (7 entries at most are read: the table has 8)
        lab::put32(self, 0x9B5, cnt == 7 ? 8 : cnt);
        for (int k = 0; k < 8; ++k) lab::putp(self, 0x9BD + 4 * k, (c.rng.u32() & 3) == 0 ? nullptr : (void*)objs[k]);
        void* sys = sysBlk;
        if ((c.rng.u32() & 3) == 0) sys = arena + 0xAD6 - 0x38;      // alias: sys+0x38 == this+0xAD6
        sc.globalPtr(0x006A8C64, sys, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZPlayer_vf006(self, nullptr, stream); });
    }
}
