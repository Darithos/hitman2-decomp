// Differential test: ZIKLNKOBJ_vf215 (0x00470C80) against the original code. Lab v2: the direct callee 0x0046F9B0 is mocked (tests/lab/callmock.h) and vtable slots 243 and 254 get mocks.
//   slot 243 / slot 254   __thiscall (this), plain RET: log the call and return a random EAX (their results never reach the RET of the original: 0x0046F9B0 overwrites EAX)
//   0x0046F9B0            __thiscall (ECX = this + 0x153), no stack args, plain RET: logs ECX and returns a random full EAX (the real callee returns 0). It also overwrites the dword
//                         at this+0x105 with a scripted value, so a reimplementation that clears this+0x105 BEFORE the call (the original does it after) shows up in the post-state.
// The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf215.cpp"

namespace {
uint32_t __fastcall M46F9B0(void* ecxv, void*) {
    lab::rec(0x0046F9B0, ecxv);
    lab::put32(static_cast<uint8_t*>(ecxv) - 0x153, 0x105, lab::ret32());      // this + 0x105
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : lab::ret32();
}
} // namespace

LAB_TEST(0x00470C80, 44, ZIKLNKOBJ_vf215) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00470C80;
    lab::MockVT vt;
    vt.set(243, (void*)&lab::MockU32<243>::fn);
    vt.set(254, (void*)&lab::MockU32<254>::fn);
    lab::CallMocks cm;
    cm.mock(0x0046F9B0, (void*)&M46F9B0);
    cm.sites({0x00470C9B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf215(self, nullptr); });
    }
}
