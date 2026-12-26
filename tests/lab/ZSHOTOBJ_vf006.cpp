// Differential test: ZSHOTOBJ_vf006 (0x00487C30) against the original code. Lab v2 mocks (tests/lab/callmock.h):
//   0x0043BC30  __thiscall(this, stream) RET 4: logs; sometimes swaps the stream's vtable (the original re-reads the stream's vtable pointer before EVERY virtual call); random full EAX (dead)
//   stream slot 6 (vf6(ptr, size), RET 8): logs the pointer and the size, writes 4 scripted bytes through the pointer (so a wrong destination shows in the post-state), also pokes random
//               values into +0x38 / +0x3C (the original clears them AFTER the last call), sometimes swaps the stream's vtable; returns a random full EAX (dead: the original returns exactly 1).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHOTOBJ_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;
void* g_vtA = nullptr;
void* g_vtB = nullptr;

uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x0043BC30, self, stream);
    if (lab::ret32() & 1u) lab::putp(stream, 0, g_vtB);
    return lab::ret32();
}
uint32_t SlotLog(uint32_t id, void* stream, uint32_t p, uint32_t n) {
    lab::rec(id, stream, p, n);
    lab::put32(reinterpret_cast<void*>(p), 0, lab::ret32());                                  // the 4 bytes the stream "reads"
    const uint32_t r = lab::ret32();
    if (r & 1u) lab::put32(g_self, 0x38, lab::ret32() | 1u);
    if (r & 2u) lab::put32(g_self, 0x3C, lab::ret32() | 1u);
    if (r & 4u) lab::putp(stream, 0, (r & 8u) ? g_vtB : g_vtA);
    return lab::ret32();
}
uint32_t __fastcall MSlot6A(void* stream, void*, uint32_t p, uint32_t n) { return SlotLog(6, stream, p, n); }
uint32_t __fastcall MSlot6B(void* stream, void*, uint32_t p, uint32_t n) { return SlotLog(0x1006, stream, p, n); }
} // namespace

LAB_TEST(0x00487C30, 94, ZSHOTOBJ_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                  // RET 4
    const Fn original = (Fn)0x00487C30;
    lab::MockVT vtA, vtB;
    vtA.set(6, (void*)&MSlot6A);
    vtB.set(6, (void*)&MSlot6B);
    g_vtA = vtA.slot;
    g_vtB = vtB.slot;
    lab::g_env.log.reserve(1u << 14);                                          // pre-size the mock log: a heap growth (syscall) inside the single-stepped original can kill the lab host
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.sites({0x00487C39});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60], stream[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSHOTOBJ_vf006(self, nullptr, stream); });
    }
    g_self = nullptr;
}
