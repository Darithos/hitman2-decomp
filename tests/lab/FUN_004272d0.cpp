// Differential test: FUN_004272d0 (0x004272D0, __stdcall free function with one stack argument, RET 4) against the original. The stream object's slot 3 (1 arg) and slot 6 (2 args: out pointer,
// count; the mock writes the next scripted id into the out pointer, -1 one time in four, and does not log the stack address) are mocked; the entry list hangs off
// g_pSysInterface(0x006A8C64)+0x98 -> +0x5D13 (head) -> chain through +0x56 with ids at +0x4E; matching entries get slot 16 (1 arg) called. EAX is compared in full (always 0xFFFFFFFF).
#include "lab.h"
#include "../../src/engine/FUN_004272d0.cpp"

namespace {
uint32_t g_ids[3];
uint32_t __fastcall Mock_S6(void* self, void*, uint32_t* out, uint32_t n) {   // stack address of `out` not logged
    lab::rec(6, self, n);
    const uint32_t r = lab::ret32();
    *out = (r & 3) == 0 ? 0xFFFFFFFFu : g_ids[(r >> 8) % 3];
    return lab::ret32();
}
}

LAB_TEST(0x004272D0, 112, FUN_004272d0) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x004272D0;
    lab::MockVT svt;
    svt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    svt.set(6, (void*)&Mock_S6);
    lab::MockVT nvt;
    nvt.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t sysblk[0x200];
    alignas(16) uint8_t eng[0x5E00];
    alignas(16) uint8_t nodes[4][0x80];
    lab::Scene sc;
    sc.add(stream, sizeof stream);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    sc.add(eng, sizeof eng);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::fill(c.rng, eng, 0x40);
        lab::putp(stream, 0, svt.slot);
        lab::putp(sysblk, 0x98, eng);
        for (auto& id : g_ids) id = c.rng.below(5);
        for (uint32_t k = 0; k < 4; ++k) {
            lab::fill(c.rng, nodes[k], sizeof nodes[k]);
            lab::putp(nodes[k], 0, nvt.slot);
            lab::put32(nodes[k], 0x4E, c.rng.below(5));
            const uint32_t nx = k + 1 + c.rng.below(3);
            lab::put32(nodes[k], 0x56, nx < 4 ? (uint32_t)(uintptr_t)nodes[nx] : 0u);
        }
        lab::put32(eng, 0x5D13, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)nodes[c.rng.below(4)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(stream); }, [&] { return h2::impl::FUN_004272d0(nullptr, nullptr, stream); });
    }
}
