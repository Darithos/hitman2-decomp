// Differential test: ZHM2MovementFall_GotControl (0x0052BC50, plain RET) against the original code. The base helper 0x00457C70 (__thiscall, ONE stack argument = a pointer to a 4-byte local,
// RET 4) is mocked at 0x0052BC59: it writes a random dword through that pointer (the whole 4-byte frame region), logs ECX and the written value (NOT the stack address, which differs between
// the two runs) and returns a scripted pointer: the local itself (what the real callee does), a separate block, this+0x82F (the alias path: no copy), or this+0x82C (overlapping source).
// EAX is compared in full; a result equal to the local's address (a stack address) is mapped to a constant before the compare. The copy to the unaligned this+0x82F and both flag bytes
// are compared through the block.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2MovementFall_GotControl.cpp"

namespace {
volatile uint32_t g_lastOut = 0;
uint8_t* g_self = nullptr;
uint8_t* g_other = nullptr;
uint32_t __fastcall M457C70(void* self, void* /*edx*/, uint32_t* out) {
    g_lastOut = (uint32_t)(uintptr_t)out;
    const uint32_t v = lab::ret32();
    *out = v;
    lab::rec(0x00457C70, self, v);
    switch (lab::ret32() & 3) {
        case 0: return (uint32_t)(uintptr_t)out;
        case 1: return (uint32_t)(uintptr_t)g_other;
        case 2: return (uint32_t)(uintptr_t)(g_self + 0x82F);
        default: return (uint32_t)(uintptr_t)(g_self + 0x82C);
    }
}
uint32_t Map(uint32_t r) { return r == g_lastOut ? 0xA5A5A5A5u : r; }
} // namespace

LAB_TEST(0x0052BC50, 45, ZHM2MovementFall_GotControl) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0052BC50;
    lab::CallMocks cm;
    cm.mock(0x00457C70, (void*)&M457C70);
    cm.sites({0x0052BC59});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x840];
    alignas(16) uint8_t other[0x20];
    g_self = self;
    g_other = other;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::Both(c, sc, c.rng.u32(), [&] { return Map(original(self)); }, [&] { return Map(h2::impl::ZHM2MovementFall_GotControl(self, nullptr)); });
    }
}
