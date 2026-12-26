// Differential test: ZWINPIC_vf135 (0x004C4730) against the original code. Mocked: the two direct calls 0x0042BDE0 (stream >> int*; __thiscall, 1 stack arg = address of a field of
// `this`, the mock stores a scripted dword through it), the stream's virtual slot 11 (no args, scripted result), and this' own slots 139 (1 arg) and 136 (2 args).
// The mocks scribble over fields of `this` that the original stores or reads AFTER them (+0x30/+0x3C/+0x40 results, +0x18 toggle, +0x1C/+0x94 arguments, +0x95 flag), so the
// store/read order is checked, not only the final values. EAX = the result of slot 136 (full 32 bits).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINPIC_vf135.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall MockIntPtr(void* stream, void*, uint32_t* p) {                   // 0x0042BDE0: ZLoadGame::operator>>(int*)
    lab::rec(0x0042BDE0, stream, p);                                                  // the address of the field (same block for both runs)
    *p = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall Slot11(void* stream, void*) {                                    // stream vtable slot 11 (displacement 0x2C), no arguments
    lab::rec(11, stream);
    if (lab::g_env.ret.u32() & 1) { lab::put32(g_self, 0x30, lab::ret32()); lab::put32(g_self, 0x3C, lab::ret32()); }
    lab::put32(g_self, 0x18, lab::ret32());                                           // read by the original AFTER the third call
    lab::put32(g_self, 0x1C, lab::ret32());
    g_self[0x94] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall Slot139(void* self, void*, uint32_t old) {                       // this vtable slot 139 (displacement 0x22C)
    lab::rec(139, self, old);
    lab::put32(self, 0x18, lab::ret32());                                             // the toggled value was stored BEFORE this call
    lab::put32(self, 0x1C, lab::ret32());                                             // read by the original AFTER this call
    ((uint8_t*)self)[0x94] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall Slot136(void* self, void*, uint32_t link, uint32_t flag) {       // this vtable slot 136 (displacement 0x220)
    lab::rec(136, self, link, flag);
    ((uint8_t*)self)[0x95] = (uint8_t)lab::ret32();                                   // the original stores 1 here AFTER the call
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C4730, 116, ZWINPIC_vf135) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C4730;
    lab::MockVT vtThis, vtStream;
    vtThis.set(139, (void*)&Slot139);
    vtThis.set(136, (void*)&Slot136);
    vtStream.set(11, (void*)&Slot11);
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MockIntPtr);
    cm.sites({0x004C473E, 0x004C4749});                                              // the two `call 0x0042bde0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0], stream[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(stream, 0, vtStream.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWINPIC_vf135(self, nullptr, stream); });
    }
}
