// Differential test: ZWINPIC_vf151 (0x004C4D60) against the original code. Mocked: this' own virtual slot 33 (no args; the original clears flag bit 0x40 in this+8 BEFORE it) and the
// two direct calls 0x0042BE20 (ZLoadGame::operator>>(bool*); __thiscall, 1 stack arg = address of this+0x84 / this+0x85, the mock stores a scripted byte through it).
// They return a scripted FULL 32-bit EAX: the original ends with `mov al,1` so EAX bits 8..31 are those of the second call's result.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINPIC_vf151.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall Slot33(void* self, void*) {                                      // this vtable slot 33 (displacement 0x84)
    lab::rec(33, self);
    lab::put32(self, 0x08, lab::ret32());                                             // the AND on this+8 happened BEFORE this call
    return lab::ret32();
}
uint32_t __fastcall MockBoolPtr(void* stream, void*, uint8_t* p) {                   // 0x0042BE20
    lab::rec(0x0042BE20, stream, p);                                                  // the address of the field
    *p = (uint8_t)lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C4D60, 55, ZWINPIC_vf151) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C4D60;
    lab::MockVT vt;
    vt.set(33, (void*)&Slot33);
    lab::CallMocks cm;
    cm.mock(0x0042BE20, (void*)&MockBoolPtr);
    cm.sites({0x004C4D7D, 0x004C4D8B});                                              // the two `call 0x0042be20` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0], stream[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        if (i & 1) lab::put32(self, 0x08, lab::get32(self, 0x08) | 0x40u);             // bit 0x40 set / clear both ways
        else       lab::put32(self, 0x08, lab::get32(self, 0x08) & ~0x40u);
        uint32_t ro = 0, rm = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return ro = original(self, stream); }, [&] { return rm = h2::impl::ZWINPIC_vf151(self, nullptr, stream); });
        if ((ro & 0xFF) != 1 || (rm & 0xFF) != 1) c.fail("AL is not 1: original=0x%08X mine=0x%08X", ro, rm);
    }
}
