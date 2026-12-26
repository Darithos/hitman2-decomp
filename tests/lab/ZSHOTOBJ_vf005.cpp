// Differential test: ZSHOTOBJ_vf005 (0x00487BD0) against the original code. Lab v2 mocks (tests/lab/callmock.h):
//   0x0043BBF0  __thiscall(this, stream) RET 4: logs; sometimes swaps the stream's vtable (the original re-reads the stream's vtable pointer before EVERY virtual call); random EAX (dead)
//   stream slot 4 (vf4(ptr, size), RET 8): logs the pointer, the size and the 4 bytes behind the pointer; sometimes swaps the stream's vtable to the second one (slot 4 logs another id) and
//               rewrites the field that is written NEXT; the LAST call returns a random FULL EAX, which must come back as (r & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHOTOBJ_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;
void* g_vtA = nullptr;
void* g_vtB = nullptr;

uint32_t __fastcall M43BBF0(void* self, void*, void* stream) {
    lab::rec(0x0043BBF0, self, stream);
    if (lab::ret32() & 1u) lab::putp(stream, 0, g_vtB);
    return lab::ret32();
}
uint32_t SlotLog(uint32_t id, void* stream, uint32_t p, uint32_t n) {
    lab::rec(id, stream, p, n);
    for (uint32_t k = 0; k < n; ++k) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(p)[k]);    // the bytes the caller asks to write
    const uint32_t r = lab::ret32();
    if (r & 1u) lab::putp(stream, 0, (r & 2u) ? g_vtB : g_vtA);
    return lab::ret32();
}
uint32_t __fastcall MSlot4A(void* stream, void*, uint32_t p, uint32_t n) { return SlotLog(4, stream, p, n); }
uint32_t __fastcall MSlot4B(void* stream, void*, uint32_t p, uint32_t n) { return SlotLog(0x1004, stream, p, n); }
} // namespace

LAB_TEST(0x00487BD0, 86, ZSHOTOBJ_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                  // RET 4
    const Fn original = (Fn)0x00487BD0;
    lab::MockVT vtA, vtB;
    vtA.set(4, (void*)&MSlot4A);
    vtB.set(4, (void*)&MSlot4B);
    g_vtA = vtA.slot;
    g_vtB = vtB.slot;
    lab::g_env.log.reserve(1u << 14);                                          // pre-size the mock log: a heap growth (syscall) inside the single-stepped original can kill the lab host
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.sites({0x00487BD9});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSHOTOBJ_vf005(self, nullptr, stream); });
    }
    g_self = nullptr;
}
