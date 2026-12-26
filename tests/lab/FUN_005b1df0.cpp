// Differential test: FUN_005b1df0 (0x005B1DF0, __thiscall, no stack args) against the original code. this+8 = pointer to a record buffer, this+0xC = used size. Records have a random size
// (5..16, the walk step) and a random flag byte at +4 (keep / drop, sometimes all kept, sometimes all dropped, sometimes none). The compaction callee 0x005A1EF0 (__cdecl, 3 args: dst, src,
// size) is mocked as a real memmove that also logs its arguments, so the compacted buffer and the final walk are compared. EAX = final walk offset (0 when nothing is kept).
#include "lab.h"
#include "callmock.h"
#include <cstring>
#include "../../src/engine/FUN_005b1df0.cpp"

namespace {
uint32_t __cdecl MMove(void* dst, const void* src, uint32_t n) {
    lab::rec(0x005A1EF0u, nullptr, (uint32_t)(uintptr_t)dst, (uint32_t)(uintptr_t)src, n);
    memmove(dst, src, n);
    return 0;
}
}

LAB_TEST(0x005B1DF0, 80, FUN_005b1df0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B1DF0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t buf[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    lab::CallMocks cm;
    cm.mock(0x005A1EF0, (void*)&MMove);
    cm.sites({0x005B1E1C});
    if (!cm.ok()) c.fail("call mock setup failed");
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        uint32_t used = 0;
        const uint32_t nrec = (i % 11 == 0) ? 0u : 1u + c.rng.below(12);
        const uint32_t mode = c.rng.below(4);
        for (uint32_t r = 0; r < nrec; ++r) {
            const uint32_t sz = 5 + c.rng.below(12);
            lab::put32(buf, used, sz);
            uint8_t flag = (uint8_t)c.rng.u32();
            if (mode == 0) flag = 1;            // keep all
            else if (mode == 1) flag = 0;       // drop all
            else if (mode == 2) flag = (uint8_t)(r & 1);
            buf[used + 4] = flag;
            used += sz;
        }
        lab::putp(self, 8, buf);
        lab::put32(self, 0xC, used);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b1df0(self, nullptr); });
    }
}
