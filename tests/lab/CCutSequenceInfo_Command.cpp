// Differential test: CCutSequenceInfo_Command (0x00493CE0, __thiscall, command word + request pointer, RET 8) against the original code. 0x00619070 (the CRT case-insensitive string
// compare: __cdecl, two stack arguments, plain RET, reads no ECX) is mocked with a __cdecl mock that logs its two arguments and returns 0 half of the time, else a non-zero value
// (sometimes with a zero low byte, so a test of AL instead of EAX would see zero). The request record (string pointer + result slot) is a separate block. The command word at
// this+0x90 equals the low word of the argument about half of the time (high bits of the argument random); EAX must be 0 in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceInfo_Command.cpp"

namespace {
int __cdecl MStricmp(const char* a, const char* b) {
    lab::rec(0x00619070u, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: case 1: return 0;
        case 2: return (int)(lab::ret32() & 0xFFFFFF00u) | 0x100;             // non-zero with a zero low byte
        default: return (int)(lab::ret32() | 1u);
    }
}
} // namespace

LAB_TEST(0x00493CE0, 51, CCutSequenceInfo_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00493CE0;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&MStricmp);
    cm.sites({0x00493CFD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0], req[16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(req, sizeof req);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, req, sizeof req);
        uint32_t cmd = c.rng.u32();
        if (c.rng.below(2) == 0) { uint16_t w; memcpy(&w, self + 0x90, 2); cmd = (cmd & 0xFFFF0000u) | w; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, req); }, [&] { return h2::impl::CCutSequenceInfo_Command(self, nullptr, cmd, req); });
    }
}
