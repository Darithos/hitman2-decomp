// Differential test: ZROOM_vf005 (0x0044EBF0) against the original code. Lab v2: the base-class save 0x0043F0B0 (__thiscall(this, stream), RET 4, only AL tested), the six stream
// writes 0x0042BDC0 (__thiscall(stream, dword), RET 4, return a scripted dword) and the vtable slots 5 (child, no args) and 8 (stream, one arg) are mocked. The full EAX is compared
// on both paths: the early return passes the 0x0043F0B0 result straight through, the normal return is `(last 0x0042BDC0 result & ~0xFF) | 1`. The mock of the 4th stream write
// replaces this->0x97 so the re-read of that field before the slot-8 call is checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_vf005.cpp"

namespace {
uint8_t* g_room = nullptr;
int g_idx = 0;
uint32_t __fastcall Mock43F0B0(void* self, void*, uint32_t stream) {
    lab::rec(0x0043F0B0, self, stream);
    const uint32_t r = lab::ret32();
    if (r & 4) return r & 0xFFFFFF00u;                                                // AL == 0, junk above
    return r | ((r & 0xFF) ? 0u : 0x21u);                                             // AL != 0
}
uint32_t __fastcall Mock42BDC0(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v);
    if (g_idx == 3 && (lab::ret32() & 1)) lab::put32(g_room, 0x97, lab::ret32());      // 4th write = the one right after the slot-5 call: change the field the original re-reads
    ++g_idx;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044EBF0, 134, ZROOM_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0044EBF0;
    lab::MockVT childVt, streamVt;
    childVt.set(5, (void*)&lab::MockU32<5>::fn);                                      // child.vf5(): result goes to the stream
    streamVt.set(8, (void*)&lab::MockU32<8, uint32_t>::fn);                           // stream.vf8(child)
    lab::CallMocks cm;
    cm.mock(0x0043F0B0, (void*)&Mock43F0B0);
    cm.mock(0x0042BDC0, (void*)&Mock42BDC0);
    cm.sites({0x0044EBF9, 0x0044EC10, 0x0044EC1E, 0x0044EC2C, 0x0044EC43, 0x0044EC5C, 0x0044EC6A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0], stream[0x40], child[0x40];
    g_room = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(child, sizeof child);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, child, sizeof child);
        lab::putp(stream, 0, streamVt.slot);
        lab::putp(child, 0, childVt.slot);
        lab::put32(self, 0x97, c.rng.below(4) == 0 ? 0u : (uint32_t)(uintptr_t)child);
        lab::Both(c, sc, c.rng.u32(), [&] { g_idx = 0; return original(self, stream); }, [&] { g_idx = 0; return h2::impl::ZROOM_vf005(self, nullptr, stream); });
    }
}
