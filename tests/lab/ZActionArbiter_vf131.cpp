// Differential test: ZActionArbiter_vf131 (0x00463420) against the original code. Lab v2:
//   0x00445300  direct callee, __thiscall(this, a) RET 4: mocked; logs `this` and the argument, and REWRITES the vtable pointer of the sub-object at +0x40 (between two
//               scripted vtables) and scribbles the dword after it, because the original re-reads [this+0x40] AFTER that call (memory re-read after a call IS re-read)
//   slot 15     of the sub-object at this+0x40: `call [eax+0x3c]` with ECX = this+0x40 and one stack argument; the mock logs its `this` and argument and returns a random FULL EAX
//               (the result of the whole function; compared in all 32 bits)
// Two scripted vtables prove the call goes through the vtable read AFTER 0x00445300, not through a cached one.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionArbiter_vf131.cpp"

namespace {
lab::MockVT g_vt131[2];
uint32_t __fastcall ZActionArbiter_vf131_M445300(void* self, void*, uint32_t a) {
    lab::rec(0x00445300, self, a);
    lab::putp(static_cast<uint8_t*>(self) + 0x40, 0, g_vt131[lab::ret32() & 1].slot);
    lab::put32(self, 0x44, lab::ret32());
    return lab::ret32();
}
// the two vtables answer slot 15 differently (different slot id in the log) so the log shows which one was used
uint32_t __fastcall ZActionArbiter_vf131_S15a(void* self, void*, uint32_t a) { lab::rec(0x000A0015, self, a); return lab::ret32(); }
uint32_t __fastcall ZActionArbiter_vf131_S15b(void* self, void*, uint32_t a) { lab::rec(0x000B0015, self, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x00463420, 29, ZActionArbiter_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00463420;
    g_vt131[0].set(15, (void*)&ZActionArbiter_vf131_S15a);
    g_vt131[1].set(15, (void*)&ZActionArbiter_vf131_S15b);
    lab::CallMocks cm;
    cm.mock(0x00445300, (void*)&ZActionArbiter_vf131_M445300);
    cm.sites({0x00463429});                                               // the `call 0x00445300` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x80];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        void* const obj = self[c.rng.u32() & 1];
        lab::putp(obj, 0x40, g_vt131[c.rng.u32() & 1].slot);              // initial vtable of the sub-object
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, a); }, [&] { return h2::impl::ZActionArbiter_vf131(obj, nullptr, a); });
    }
}
