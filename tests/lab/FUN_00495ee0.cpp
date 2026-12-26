// Differential test: FUN_00495ee0 (0x00495EE0) against the original code. __thiscall with one stack argument (a1 = an object pointer, RET 4). Mocked callees, all __thiscall RET 4 and logging ECX + the
// argument: 0x004FF520(this, a1) at 0x00495EE9 (MockBool: AL = 0/1, upper EAX bits junk: the AL == 0 path returns the callee's EAX in full), 0x0042BDC0(a1, dword [this+0x7A]) at 0x00495F01 and
// 0x0042BE00(a1, byte [this+0x96] zero-extended) at 0x00495F11 (full-EAX results; the function returns (r & ~0xFF) | 1 from the last one). The mock of 0x004FF520 also rewrites the dword at
// this+0x7A and the byte at this+0x96 half of the time, so a field read BEFORE the call instead of after it shows up.
// Not driven with the real callees: the real 0x004FF520 always returns AL = 1, so its AL == 0 path is dead in the game (callee-EAX rule: see the source header).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00495ee0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M4FF520(void* self, void*, uint32_t a1) {
    lab::rec(0x004FF520, self, a1);
    const uint32_t r = lab::ret32();
    if (g_self && (r & 0x100u)) {
        const uint32_t v = lab::ret32();
        std::memcpy(g_self + 0x7A, &v, 4);
        g_self[0x96] = static_cast<uint8_t>(lab::ret32());
    }
    return (r & 0x200u) ? (r & 0xFFFFFF00u) | ((r >> 12) & 1u) : r;
}
} // namespace

LAB_TEST(0x00495EE0, 61, FUN_00495ee0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00495EE0;
    lab::CallMocks cm;
    cm.mock(0x004FF520, (void*)&M4FF520);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x00495EE9, 0x00495F01, 0x00495F11});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t other[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        void* a1 = (c.rng.below(4) == 0) ? (void*)(uintptr_t)c.rng.u32() : (void*)other;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); },
                                      [&] { return h2::impl::FUN_00495ee0(self, nullptr, a1); });
    }
    g_self = nullptr;
}
