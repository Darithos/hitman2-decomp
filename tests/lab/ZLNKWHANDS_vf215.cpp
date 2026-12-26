// Differential test: ZLNKWHANDS_vf215 (0x00480900) against the original code. The two direct calls 0x00470C80 (this) and 0x0046F9B0 (this+0x293) are mocked (__thiscall, no stack args, plain
// RET). Both mocks scribble random dwords over every field the function stores to afterwards (+0x205, +0x3DD..+0x3FD, +0x40E), so the order (calls first, stores after) shows in the
// post-state. The original ends with `xor eax,eax`: the full EAX (0) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf215.cpp"

namespace {
void scribble(uint8_t* obj) {
    lab::put32(obj, 0x205, lab::ret32());
    for (unsigned off = 0x3DD; off <= 0x3FD; off += 4) lab::put32(obj, off, lab::ret32());
    lab::put32(obj, 0x40D, lab::ret32());                                             // covers the byte at +0x40E (and +0x40D, which must stay as the mock left it)
    lab::put32(obj, 0x411, lab::ret32());
}
uint32_t __fastcall Mock470C80(void* self, void*) {
    lab::rec(0x00470C80, self);
    scribble(static_cast<uint8_t*>(self));
    return lab::ret32();
}
uint32_t __fastcall Mock46F9B0(void* self, void*) {                                   // this = object + 0x293
    lab::rec(0x0046F9B0, self);
    scribble(static_cast<uint8_t*>(self) - 0x293);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00480900, 93, ZLNKWHANDS_vf215) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00480900;
    lab::CallMocks cm;
    cm.mock(0x00470C80, (void*)&Mock470C80);
    cm.mock(0x0046F9B0, (void*)&Mock46F9B0);
    cm.sites({0x00480903, 0x0048090E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x430];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf215(self, nullptr); });
    }
}
