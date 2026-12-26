// Differential test: FUN_005b4630 (0x005B4630) against the original code. The lookup 0x005B44A0 (__thiscall on this+4, one stack argument, RET 4; call site 0x005B4638) is mocked: it logs
// ECX (= this+4) and the name and returns a pointer from g_retPtrs: the record (two thirds of the time) or null. The record lives in an arena; `dest` and `extra` are separate blocks most
// of the time, but also overlap the record (dest = record + small offset, extra inside the record, including +0 and +0x1A) so the order of the stores (extra first, then the forward
// dword/word copy) and the overlapping-copy behaviour are compared. EAX = 0 on failure, (record & 0xFFFFFF00) | 1 on success: compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b4630.cpp"

LAB_TEST(0x005B4630, 55, FUN_005b4630) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, void*, void*);
    const Fn original = (Fn)0x005B4630;
    lab::CallMocks cm;
    cm.mock(0x005B44A0, (void*)&lab::MockPtr<0x005B44A0, const void*>::fn);
    cm.sites({0x005B4638});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t dst[0x40];
    alignas(16) uint8_t ext[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    sc.add(dst, sizeof dst);
    sc.add(ext, sizeof ext);
    uint8_t* const rec = arena + 0x20 + 3;          // an unaligned record
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, dst, sizeof dst);
        lab::fill(c.rng, ext, sizeof ext);
        lab::g_retPtrs.clear();
        lab::g_retPtrs.push_back(rec);
        lab::g_retPtrs.push_back(rec);
        lab::g_retPtrs.push_back(nullptr);
        void* d = dst + c.rng.below(8);
        void* e = ext + (c.rng.below(3) * 4);
        switch (c.rng.below(10)) {
            case 6: d = rec + (int)c.rng.below(41) - 20; break;            // destination overlaps the record
            case 7: e = rec + 0x1A; break;                                 // extra = the record's own +0x1A dword
            case 8: e = rec + c.rng.below(0x28); break;                    // extra somewhere inside the record
            case 9: e = rec; d = rec + 4 * c.rng.below(5); break;
            default: break;
        }
        const uint32_t name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (const void*)(uintptr_t)name, d, e); }, [&] { return h2::impl::FUN_005b4630(self, nullptr, (const void*)(uintptr_t)name, d, e); });
    }
    lab::g_retPtrs.clear();
}
