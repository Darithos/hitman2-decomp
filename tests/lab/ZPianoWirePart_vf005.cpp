// Differential test: ZPianoWirePart_vf005 (0x005057A0) against the original code. Lab v2: the direct calls 0x0043BBF0, 0x0042BE00, 0x0042BDC0 are mocked.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZPianoWirePart_vf005.cpp"

static uint8_t* g_vf005_self = nullptr;                                  // the mock of the first stream write changes this+0x19: the original must RE-READ it afterwards

// 0x0043BBF0: __thiscall (this, 1 stack arg). Only AL is tested: AL == 0 about half of the time (the whole EAX, incl. random upper bits, is the function's result then).
static uint32_t __fastcall ZPianoWirePart_vf005_Mock43BBF0(void* self, void*, void* a) {
    lab::rec(0x0043BBF0, self, a);
    uint32_t r = lab::ret32();
    if (lab::ret32() & 1u) r &= ~0xFFu;
    else if ((r & 0xFFu) == 0) r |= 0x40u;
    return r;
}
// 0x0042BE00: __thiscall on the stream, 1 stack arg (the byte at this+0x18, zero-extended); scribbles over this+0x19..0x1C afterwards.
static uint32_t __fastcall ZPianoWirePart_vf005_Mock42BE00(void* self, void*, uint32_t v) {
    lab::rec(0x0042BE00, self, v);
    const uint32_t r = lab::ret32();
    if (g_vf005_self) lab::put32(g_vf005_self, 0x19, lab::ret32());
    return r;
}

LAB_TEST(0x005057A0, 54, ZPianoWirePart_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005057A0;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&ZPianoWirePart_vf005_Mock43BBF0);
    cm.mock(0x0042BE00, (void*)&ZPianoWirePart_vf005_Mock42BE00);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);        // __thiscall on the stream, 1 stack arg (the dword at this+0x19); EAX upper bits reach our EAX
    cm.sites({0x005057A9, 0x005057BF, 0x005057CA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    g_vf005_self = self;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        if (c.rng.coin()) self[0x18] = (uint8_t)(c.rng.coin() ? 0xFF : 0x00);           // byte boundary values (zero extension)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZPianoWirePart_vf005(self, nullptr, arg); });
    }
    g_vf005_self = nullptr;
}
