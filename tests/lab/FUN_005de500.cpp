// Differential test: FUN_005de500 (0x005DE500, allocate a node and construct a copy of `src` in it, one stack argument, RET 4, ECX not read) against the original code.
//   0x005C9380 (allocator, call site 0x005DE503): __stdcall, one argument; returns a scripted FULL EAX (the node).
//   0x005DE540 (constructor body, call site 0x005DE511): TRUE REGISTER CONVENTION, ECX = node + 0xD and EDX = src, plain RET, no stack argument: a __fastcall(ecx, edx) mock that logs both.
// EAX must be the allocator result in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005de500.cpp"

namespace {
uint32_t __stdcall M5C9380(uint32_t size) {
    lab::rec(0x005C9380, nullptr, size);
    return lab::ret32();
}
uint32_t __fastcall M5DE540(uint32_t ecxv, uint32_t edxv) {
    lab::rec(0x005DE540, (void*)(uintptr_t)ecxv, edxv);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DE500, 28, FUN_005de500) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DE500;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&M5C9380);
    cm.mock(0x005DE540, (void*)&M5DE540);
    cm.sites({0x005DE503, 0x005DE511});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t src = c.rng.u32();
        void* ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, src); }, [&] { return h2::impl::FUN_005de500(ecxv, nullptr, src); });
    }
}
