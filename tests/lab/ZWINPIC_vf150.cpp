// Differential test: ZWINPIC_vf150 (0x004C4D20) against the original code. The two direct calls 0x0042BE00 (ZSaveGame::operator<<(bool); __thiscall, 1 stack arg) are mocked: they log
// `this` (the stream) and the pushed dword (a byte ZERO-extended), scribble over this+8 and this+0x85 (the original clears flag bit 0x40 BEFORE the first call and reads the byte at
// +0x85 AFTER it) and return a scripted FULL 32-bit EAX: the original ends with `mov al,1` so EAX bits 8..31 are those of the second call's result.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINPIC_vf150.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall MockBool(void* stream, void*, uint32_t v) {                      // 0x0042BE00
    lab::rec(0x0042BE00, stream, v);
    lab::put32(g_self, 0x08, lab::ret32());
    g_self[0x85] = (uint8_t)lab::ret32();
    g_self[0x84] = (uint8_t)lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C4D20, 56, ZWINPIC_vf150) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C4D20;
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&MockBool);
    cm.sites({0x004C4D3C, 0x004C4D4C});                                              // the two `call 0x0042be00` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0], stream[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if (i & 1) { self[0x84] |= 0x80; self[0x85] |= 0x80; }                         // high bit set: a sign-extending read would show
        if (i & 2) lab::put32(self, 0x08, lab::get32(self, 0x08) | 0x40u);             // bit 0x40 set / clear both ways
        else       lab::put32(self, 0x08, lab::get32(self, 0x08) & ~0x40u);
        uint32_t ro = 0, rm = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return ro = original(self, stream); }, [&] { return rm = h2::impl::ZWINPIC_vf150(self, nullptr, stream); });
        if ((ro & 0xFF) != 1 || (rm & 0xFF) != 1) c.fail("AL is not 1: original=0x%08X mine=0x%08X", ro, rm);
    }
}
