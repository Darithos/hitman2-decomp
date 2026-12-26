// Differential test: ZWINPIC_vf134 (0x004C46E0) against the original code. The two direct calls 0x0042BDC0 (stream << int; __thiscall, 1 stack arg) are mocked and the stream's
// virtual slot 9 (1 stack arg) is a mock too. Every mock scribbles over the fields of `this` that the original has NOT read yet, so a version that reads a field too early
// (or too late) logs a different value. EAX is the result of the last slot-9 call (full 32 bits compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINPIC_vf134.cpp"

namespace {
uint8_t* g_self = nullptr;
void scribble(std::initializer_list<uint32_t> offs) { for (uint32_t o : offs) lab::put32(g_self, o, lab::ret32()); }
uint32_t __fastcall MockInt(void* stream, void*, uint32_t v) {                       // 0x0042BDC0: ZSaveGame::operator<<(int)
    lab::rec(0x0042BDC0, stream, v);
    scribble({0x38, 0x30, 0x3C, 0x40});
    return lab::ret32();
}
uint32_t __fastcall Slot9(void* stream, void*, uint32_t v) {                         // stream vtable slot 9 (displacement 0x24)
    lab::rec(9, stream, v);
    scribble({0x3C, 0x40});
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C46E0, 68, ZWINPIC_vf134) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C46E0;
    lab::MockVT vt;
    vt.set(9, (void*)&Slot9);
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&MockInt);
    cm.sites({0x004C46EE, 0x004C46F9});                                              // the two `call 0x0042bdc0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0], stream[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWINPIC_vf134(self, nullptr, stream); });
    }
}
