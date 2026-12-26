// Differential test: ZActor_vf203 (0x0046A610) against the original code. Lab v2: the direct call 0x00470740 (__thiscall, 3 stack args, RET 12) is mocked; vtable slots 366 / 367 /
// 243 are mock methods. The call log (slot, this, every argument; the FULL first dword goes to 0x00470740) and EAX (the last call's scripted 32-bit result) are compared. The tested
// fields get boundary values: only the LOW byte of a1 may decide, the byte at +0x66F is zero / non-zero, the UNALIGNED dword at +0x5AD is zero / non-zero in its low byte only /
// in its high byte only (a byte read instead of a dword read would differ).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf203.cpp"

LAB_TEST(0x0046A610, 85, ZActor_vf203) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046A610;
    lab::MockVT vt;
    vt.set(366, (void*)&lab::MockU32<366, uint32_t>::fn);
    vt.set(367, (void*)&lab::MockU32<367>::fn);
    vt.set(243, (void*)&lab::MockU32<243>::fn);
    lab::CallMocks cm;
    cm.mock(0x00470740, (void*)&lab::MockU32<0x00470740, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0046A65B});                                                           // the `call 0x00470740` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        switch (c.rng.below(3)) { case 0: self[0x66F] = 0; break; case 1: self[0x66F] = 1; break; default: break; }
        switch (c.rng.below(5)) {
            case 0: lab::put32(self, 0x5AD, 0); break;                                // zero
            case 1: lab::put32(self, 0x5AD, 0); self[0x5AD] = 1; break;               // low byte only
            case 2: lab::put32(self, 0x5AD, 0); self[0x5B0] = 0x80; break;            // high byte only
            case 3: lab::put32(self, 0x5AD, 0); self[0x5AE] = 0x40; break;
            default: break;                                                           // random (almost surely non-zero)
        }
        uint32_t a1 = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: a1 &= 0xFFFFFF00u; break;                                         // low byte zero, upper bytes random: the call is skipped but a1 is forwarded in full
            case 1: a1 = (a1 & 0xFFFFFF00u) | 1u; break;
            case 2: a1 = 0; break;
            default: break;
        }
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZActor_vf203(self, nullptr, a1, a2, a3); });
    }
}
