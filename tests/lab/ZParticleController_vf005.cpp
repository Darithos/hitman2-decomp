// Differential test: ZParticleController_vf005 (0x00446960) against the original code. Lab v2 mocks (tests/lab/callmock.h):
//   0x0043BBF0  __thiscall(this, stream) RET 4: logs, resets the 0x0042BDC0 call counter, re-writes the fields the original reads LATER (+0x28018, +0x2841C, the first table cells) and sometimes swaps
//               the stream's vtable (the original reads the vtable pointer after this call); returns a random full EAX (dead in the original)
//   0x0042BDC0  __thiscall(stream, int) RET 4: logs the stream and the value, then OVERWRITES THE DWORD THE ORIGINAL READS NEXT (the table is read dword by dword, each right before its own call),
//               sometimes +0x2841C (read after the loop) and sometimes swaps the stream's vtable; so a reimplementation that reads a dword too early shows up. Returns a random EAX (dead)
//   stream slot 4 (vf4(ptr, size), RET 8): logs the pointer, the size and the first bytes behind the pointer; the LAST call returns a random FULL EAX, which must come back as
//               (r & 0xFFFFFF00) | 1.
// The table at +0x2801C is a list of 8-byte cells (key, value) that ends at the first zero key or after 0x80 cells: counts 0..6 (most cases), 10..14, 40, 100..128 and the cap 126/127/128 (1 case in 12 each),
// two non-zero keys right after the terminator (an over-reading count shows), zeros after them.
// Host note: the mock call log is pre-reserved. A heap growth (a syscall) inside the single-stepped original killed the lab host (exit 0x80000004) before this was done.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleController_vf005.cpp"

namespace {
constexpr size_t kObj = 0x28430;
uint8_t* g_self = nullptr;
uint8_t* g_buf2 = nullptr;
void* g_vtB = nullptr;
uint32_t g_k = 0;                                                    // index of the current 0x0042BDC0 call of this run (reset by the first mock, 0x0043BBF0)
bool g_inOrig = false;                                               // true while the ORIGINAL runs (single-stepped)
// The mocks do a lot of work; stepping through every instruction of them costs ~1 ms per call (180 s watchdog). Only the original's own instructions are needed for the coverage, so a mock
// switches the trap flag off while it runs (only during the original's run) and back on right before it returns into the original.
struct Untraced {
    bool was;
    Untraced() : was(g_inOrig) { if (was) lab::TraceOff(); }
    ~Untraced() { if (was) lab::TraceOn(); }
};

void PokeHead() {                                                    // fields the original reads AFTER the current call
    const uint32_t r = lab::ret32();
    if (r & 1u) lab::put32(g_self, 0x28018, lab::ret32());
    if (r & 2u) lab::put32(g_self, 0x2841C, lab::ret32() & 1 ? reinterpret_cast<uint32_t>(g_buf2) + (lab::ret32() & 0x30) : lab::ret32());
    if (r & 4u) lab::put32(g_self, 0x2801C, 0);                         // key cell 0 := 0 (the count loop runs after these calls; only ever SHORTENS the run)
    if (r & 8u) lab::put32(g_self, 0x28020, lab::ret32());              // value cell 0
}
uint32_t __fastcall M43BBF0(void* self, void*, void* stream) {
    Untraced ut;
    g_k = 0;
    lab::rec(0x0043BBF0, self, stream);
    PokeHead();
    if (lab::ret32() & 1u) lab::putp(stream, 0, g_vtB);
    return lab::ret32();
}
uint32_t __fastcall M42BDC0(void* stream, void*, uint32_t v) {
    Untraced ut;
    lab::rec(0x0042BDC0, stream, v);
    const uint32_t k = g_k++;                                        // k = 0: [+0x28018]; k = 1: the count; k >= 2: the table dwords in memory order
    const uint32_t r = lab::ret32();
    const uint32_t next = k == 0 ? 0x2801Cu + 8u * ((r >> 8) & 7u) : 0x2801Cu + 4u * (k - 1u);   // the dword read next (k == 0: some key cell of the count loop)
    if ((r & 3u) != 0 && next <= 0x2841Cu) lab::put32(g_self, next, k == 0 ? 0u : lab::ret32());   // k == 0: only zero a key cell (shortens the run); later dwords are plain data
    if (r & 4u) lab::put32(g_self, 0x2841C, lab::ret32() & 1 ? reinterpret_cast<uint32_t>(g_buf2) + (lab::ret32() & 0x30) : lab::ret32());   // read after the loop
    if ((r & 0x70u) == 0) lab::putp(stream, 0, g_vtB);
    return lab::ret32();
}
uint32_t SlotLog(uint32_t id, void* stream, uint32_t p, uint32_t n) {
    Untraced ut;
    lab::rec(id, stream, p, n);
    if (p == reinterpret_cast<uint32_t>(g_self + 0x18) || p == reinterpret_cast<uint32_t>(g_buf2)) {   // only dereference pointers into the test memory
        for (int k = 0; k < 16; ++k) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(p)[k]);
    }
    PokeHead();
    return lab::ret32();
}
uint32_t __fastcall MSlot4A(void* stream, void*, uint32_t p, uint32_t n) { return SlotLog(4, stream, p, n); }
uint32_t __fastcall MSlot4B(void* stream, void*, uint32_t p, uint32_t n) { return SlotLog(0x1004, stream, p, n); }
} // namespace

LAB_TEST(0x00446960, 151, ZParticleController_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                  // RET 4
    const Fn original = (Fn)0x00446960;
    static uint8_t self[kObj];
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t buf2[0x100];
    lab::MockVT vtA, vtB;
    vtA.set(4, (void*)&MSlot4A);
    vtB.set(4, (void*)&MSlot4B);
    g_vtB = vtB.slot;
    g_self = self;
    g_buf2 = buf2;
    lab::g_env.log.reserve(1u << 16);                                 // no heap growth while the original is single-stepped
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.sites({0x0044696A, 0x00446988, 0x004469AB, 0x004469C6, 0x004469D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(self, 0x80);                                                  // the head (the +0x18 block starts here; the rest of the 0x28000-byte block is never touched by either side)
    sc.add(self + 0x28000, kObj - 0x28000);                              // the counter, the table and the buffer pointer
    sc.add(stream, sizeof stream);
    sc.add(buf2, sizeof buf2);
    memset(self, 0, kObj);
    static const uint32_t kBig[] = {126, 127, 128, 128};
    for (int i = 0; i < 3000; ++i) {
        // object: random head and table, zero elsewhere
        lab::fill(c.rng, self + 0x18, 0x40);
        lab::fill(c.rng, self + 0x28018, kObj - 0x28018);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, buf2, sizeof buf2);
        const uint32_t n = (i % 12 == 5) ? kBig[c.rng.below(4)] : (i % 12 == 6) ? 100 + c.rng.below(29) : (i % 12 == 7) ? 40 : (i % 12 == 8) ? 10 + c.rng.below(5) : c.rng.below(7);
        for (uint32_t k = 0; k < n; ++k) {
            uint32_t key = c.rng.u32();
            if (key == 0) key = 1;
            lab::put32(self, 0x2801C + 8 * k, key);
        }
        if (n < 0x80) lab::put32(self, 0x2801C + 8 * n, 0);                    // terminator
        for (uint32_t k = n + 1; k < 0x80; ++k) lab::put32(self, 0x2801C + 8 * k, (k <= n + 2) ? (c.rng.u32() | 1u) : 0u);   // two non-zero keys right after it (an over-reading count shows), then zeros
        lab::putp(self, 0x2841C, (i % 3 == 0) ? static_cast<void*>(buf2) : reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32() & ~0xFFu)));
        lab::putp(stream, 0, (i & 2) ? vtB.slot : vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { g_inOrig = true; const uint32_t r = original(self, stream); g_inOrig = false; return r; }, [&] { return h2::impl::ZParticleController_vf005(self, nullptr, stream); });
    }
    g_self = nullptr;
}
