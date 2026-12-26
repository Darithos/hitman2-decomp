// Differential test: CCheckVisible_OnCheckVisibleTo (0x0048E4F0, __thiscall, one stack argument = the message pointer, RET 4) against the original code. Direct callee 0x0048E760 (RET 8, site
// 0x0048E502; custom mock: logs the key, writes a small index (0..3) through the out pointer, returns AL zero / non-zero with junk above: only AL is tested). The 200-entry object table (8-byte
// records at this+0x7E) gets keys from a small pool shared with the message's second dword (first match wins, duplicates, misses); the record words (this+index*0x1B0+0x6BE+0x20+i*2) cover
// all four bit-15 / bit-14 combinations. EAX is 0 or 1 (compared in full); msg+8 is in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CCheckVisible_OnCheckVisibleTo.cpp"

namespace {
uint32_t __fastcall syc_e4f0_D760(void* self, void*, uint32_t* out, uint32_t key) {
    lab::rec(0x0048E760, self, key);
    const uint32_t r = lab::ret32();
    *out = lab::ret32() % 4u;
    return (r % 3u == 0u) ? (r & 0xFFFFFF00u) : (r | 1u);
}
} // namespace

LAB_TEST(0x0048E4F0, 138, CCheckVisible_OnCheckVisibleTo) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0048E4F0;
    lab::CallMocks cm;
    cm.mock(0x0048E760, (void*)&syc_e4f0_D760);
    cm.sites({0x0048E502});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1000];
    alignas(16) uint8_t msg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(msg, sizeof msg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, msg, sizeof msg);
        const bool pool = c.rng.below(4) != 0;
        for (uint32_t r = 0; r < 200; ++r) lab::put32(self, 0x7E + r * 8, pool ? c.rng.below(40) : c.rng.u32());
        const uint32_t key = (c.rng.below(5) == 0) ? 1000u + c.rng.below(10) : lab::get32(self, 0x7E + c.rng.below(200) * 8);
        lab::put32(msg, 4, key);
        if (c.rng.below(2) == 0) {                           // make the matching record's word hit the bit-15 / bit-14 combinations
            for (uint32_t k = 0; k < 4; ++k) for (uint32_t r = 0; r < 200; r += 7) lab::put32(self, 0x6BE + k * 0x1B0 + 0x20 + r * 2, c.rng.u32() | 0xC000u);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg); }, [&] { return h2::impl::CCheckVisible_OnCheckVisibleTo(self, nullptr, msg); });
    }
}
