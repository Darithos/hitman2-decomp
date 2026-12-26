// Differential test: ZMovementGuide_Load (0x00459620, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. The stream readers are __thiscall on the stream with ONE stack
// argument (the destination ADDRESS), RET 4, random full EAX: 0x0042BDE0 (dword), 0x0042BE20 (byte), 0x0042BEA0 (12 bytes); each mock logs the destination as an offset into this (0xFFFFFFFF for the two frame
// destinations: a local and the argument slot) and WRITES scripted bytes of the reader's width through it, so the two dwords the lookups later push (B first, then A) prove which destination got which read.
// 0x004587E0 (site 0x0045962A, thiscall, ECX = this, one argument = the stream, RET 4). 0x00424330 (sites 0x004596F2 / 0x0045970E, thiscall RET 4, ECX = [[0x006A8C64]+0x98], one argument, random full EAX:
// the last result reaches the upper 24 bits of EAX). [0x006A8C64] is a declared pointer global (system interface block, [sys+0x98] = the engine block).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMovementGuide_Load.cpp"

namespace {
uint8_t* g_mgSelf = nullptr;
uint32_t mg_off(const void* p) { const uint8_t* q = static_cast<const uint8_t*>(p); return (q >= g_mgSelf && q < g_mgSelf + 0x4A0) ? (uint32_t)(q - g_mgSelf) : 0xFFFFFFFFu; }
template <int N, int W> uint32_t __fastcall mg_Rd(void* stream, void*, uint8_t* dst) {
    lab::rec(N, stream, mg_off(dst));
    for (int k = 0; k < W; ++k) dst[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall mg_M87E0(void* self, void*, void* stream) { lab::rec(0x004587E0, stream, mg_off(self)); return lab::ret32(); }
} // namespace

LAB_TEST(0x00459620, 257, ZMovementGuide_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00459620;
    lab::CallMocks cm;
    cm.mock(0x004587E0, (void*)&mg_M87E0);
    cm.mock(0x0042BDE0, (void*)&mg_Rd<0x0042BDE0, 4>);
    cm.mock(0x0042BE20, (void*)&mg_Rd<0x0042BE20, 1>);
    cm.mock(0x0042BEA0, (void*)&mg_Rd<0x0042BEA0, 12>);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0045962A, 0x00459638, 0x00459644, 0x00459650, 0x0045965E, 0x0045966C, 0x0045967A, 0x00459688, 0x00459696, 0x004596A4, 0x004596B2, 0x004596C0, 0x004596CE, 0x004596DC, 0x004596F2, 0x0045970E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x4A0];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t sysblk[0x2000];
    alignas(16) uint8_t eng[0x100];
    g_mgSelf = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(eng, sizeof eng);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::fill(c.rng, eng, sizeof eng);
        lab::putp(sysblk, 0x98, eng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMovementGuide_Load(self, nullptr, stream); });
    }
}
