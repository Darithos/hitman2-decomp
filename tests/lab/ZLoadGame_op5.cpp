// Differential test: ZLoadGame_op5 (0x0042BFA0, operator>>(char**)) against the original code. Virtual slot 6 of the load object is a mock (it is used twice: the 4-byte
// length read into the original's local, then the data read into the buffer the allocator returned); the direct __cdecl callee 0x004DFA10 (the allocator) is mocked by
// call-site rewriting (callmock.h).
//
//  * the length mock writes the scripted length through the pointer (a stack address: logged by value, not by address);
//  * the allocator mock sometimes rewrites the length local (the original re-reads it after the call, so the data read gets the new length);
//  * in about one case in six the destination pointer IS the load object itself: the original stores the new pointer at +0 BEFORE it loads the vtable for the
//    data read, and the allocator then returns a second vtable (slot 6 logs a different id), so the order of the store and the vtable load shows up in the log.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZLoadGame_op5.cpp"

namespace {
uint32_t* g_lenPtr = nullptr;
uint32_t g_len = 0;          // scripted length for this case
uint32_t g_calls6 = 0;       // slot-6 calls so far in this run
uint32_t g_allocRet = 0;     // what the allocator returns in this case
template <unsigned TAG> uint32_t __fastcall Slot6(void* self, void*, void* p, uint32_t n) {
    if (g_calls6++ == 0) {
        lab::rec(0x60, self, n);                      // length read: the pointer is a stack address
        g_lenPtr = static_cast<uint32_t*>(p);
        *g_lenPtr = g_len;
    } else {
        lab::rec(TAG, self, p, n);                    // data read into the allocated buffer: p is the scripted allocator result
    }
    return lab::ret32();
}
uint32_t __cdecl M004DFA10(uint32_t n) {              // the allocator: __cdecl, one stack arg
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    if (r & 1) *g_lenPtr = (r >> 1) % 0x40;           // changes the length local after the fact (may become 0)
    return g_allocRet;
}
} // namespace

LAB_TEST(0x0042BFA0, 78, ZLoadGame_op5) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042BFA0;
    lab::MockVT vtA, vtB;
    vtA.set(6, (void*)&Slot6<6>);
    vtB.set(6, (void*)&Slot6<0x66>);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M004DFA10);
    cm.sites({0x0042BFBB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], dst[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dst, sizeof dst);
        lab::putp(self, 0, vtA.slot);
        g_len = (c.rng.below(4) == 0) ? 0u : 1u + c.rng.below(0x40);
        const bool alias = c.rng.below(6) == 0;
        void* const out = alias ? static_cast<void*>(self) : static_cast<void*>(dst + 4 * c.rng.below(4));
        g_allocRet = alias ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(vtB.slot)) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_calls6 = 0; return original(self, out); },
                  [&] { g_calls6 = 0; return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::impl::ZLoadGame_op5(self, nullptr, out))); });
    }
}
