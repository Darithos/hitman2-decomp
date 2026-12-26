// Differential test: FUN_004d8d20 (0x004D8D20, __thiscall + 1 stack argument, RET 4) against the original code. 0x0042BDE0 (operator>>: __thiscall on the stream, one stack argument = the
// destination ADDRESS, RET 4, returns the stream in all of EAX) is mocked at both call sites; the mock logs ECX and the pointer, writes a scripted dword through it (so the destination
// pointer shows in the post-state) and returns a random EAX, of which the reimplementation must keep bits 8..31 and set the low byte to 1. The flags dword this+8 is compared as memory.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d8d20.cpp"

namespace {
uint32_t __fastcall M42BDE0(void* self, void*, uint8_t* dst) {
    lab::rec(0x0042BDE0, self, dst);
    const uint32_t v = lab::ret32();
    memcpy(dst, &v, 4);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D8D20, 46, FUN_004d8d20) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D8D20;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.sites({0x004D8D37, 0x004D8D42});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if ((i & 3) == 0) { uint32_t v = 0xFFFFFFFFu; memcpy(self + 8, &v, 4); }       // bit 6 set
        if ((i & 3) == 1) { uint32_t v = 0u; memcpy(self + 8, &v, 4); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d8d20(self, nullptr, stream); });
    }
}
