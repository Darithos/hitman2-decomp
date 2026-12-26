// Differential test: ZGEOM_vf117 (0x0043E2E0) against the original code.
//   0x005BBFA0  __thiscall (ECX = this->8), 2 stack args, RET 8; called twice with the arguments swapped; the result of the SECOND call is EAX on the fall-out paths
//   0x005BDBA0  __thiscall (ECX = this->8), only AL is tested; the mock returns AL == 0 with junk above it a quarter of the time, else a non-zero AL with junk above
//   0x0040D7D0  __thiscall (ECX = the vf20 result), returns an object pointer or 0 (MockPtr: pointers from g_retPtrs, two null entries). The objects' flag bytes at +0x20 and
//               +0x8 are random, so the "flag 1 set and flag 4 clear" early exit (EAX = that object) is hit in a fraction of the runs.
//   slot 18 / 20 of the list object fill / advance a 12-byte iterator buffer on the original's stack (the top of its 0xC frame); the mocks write all 12 bytes and the
//   slot-20 mock LOGS the buffer content it receives (by value), so the same buffer with the same content must be passed each time
// To catch stale pointers, the mocks sometimes swap this->0x10 between two nodes and the list pointer between two list objects: the original re-reads both before every vf20 call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf117.cpp"

namespace {
uint8_t* g_self;
uint8_t* g_X[2];
uint8_t* g_Y[2];

void churn() {
    const uint32_t r = lab::ret32();
    if ((r % 5) == 0) lab::putp(g_self, 0x10, g_X[(r >> 8) & 1]);
    if ((r % 7) == 0) lab::putp(g_X[(r >> 12) & 1], 8, g_Y[(r >> 16) & 1]);
}
uint32_t __fastcall Mock5BDBA0(void* self, void*) {
    lab::rec(0x005BDBA0, self);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return r & 0xFFFFFF00u;                                    // AL == 0, junk above
    return (r & 0xFFFFFF00u) | ((r & 0xFF) ? (r & 0xFF) : 0x80u);                // AL != 0, junk above
}
uint32_t __fastcall Slot18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) it[k] = lab::ret32();
    if ((lab::ret32() & 3) == 0) it[0] = 0;
    churn();
    return lab::ret32();
}
uint32_t __fastcall Slot20(void* self, void*, uint32_t* it) {
    lab::rec(20, self, it[0], it[1], it[2]);
    for (int k = 0; k < 3; ++k) it[k] = lab::ret32();
    if ((lab::ret32() & 3) == 0) it[0] = 0;                                      // the cursor: the loop ends when it is 0
    churn();
    return lab::ret32();                                                         // the "next element" handle, passed on in ECX to 0x0040D7D0
}
} // namespace

LAB_TEST(0x0043E2E0, 147, ZGEOM_vf117) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043E2E0;
    lab::MockVT vt;
    vt.set(18, (void*)&Slot18);
    vt.set(20, (void*)&Slot20);
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x005BDBA0, (void*)&Mock5BDBA0);
    cm.mock(0x0040D7D0, (void*)&lab::MockPtr<0x0040D7D0>::fn);
    cm.sites({0x0043E2F0, 0x0043E2F8, 0x0043E332, 0x0043E369});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], X[2][0x20], Y[2][0x20], obj[4][0x40];
    g_self = self;
    g_X[0] = X[0]; g_X[1] = X[1];
    g_Y[0] = Y[0]; g_Y[1] = Y[1];
    lab::g_retPtrs = {obj[0], obj[1], obj[2], obj[3], nullptr, nullptr};
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& b : X) sc.add(b, sizeof b);
    for (auto& b : Y) sc.add(b, sizeof b);
    for (auto& b : obj) sc.add(b, sizeof b);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& b : X) lab::fill(c.rng, b, sizeof b);
        for (auto& b : Y) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vt.slot); }
        for (auto& b : obj) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vt.slot); }
        lab::put32(self, 8, c.rng.u32());                                        // the ECX of 0x005BBFA0 / 0x005BDBA0: any value, it is only passed on
        lab::putp(self, 0x10, X[0]);
        lab::putp(X[0], 8, Y[0]);
        lab::putp(X[1], 8, Y[1]);
        if (c.rng.below(6) == 0) lab::put32(X[0], 8, 0);                         // no list object
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf117(self, nullptr); });
    }
}
