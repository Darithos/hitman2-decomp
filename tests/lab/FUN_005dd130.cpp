// Differential test: FUN_005dd130 (0x005DD130, __thiscall(a1, a2), RET 8, no direct calls) against the original code: erase of the range [*a1, *a1 + *a2) from a vector of 8-byte records ({ptr, kind byte at +4};
// this+0 = data, this+8 = size). Records with kind 4 get a virtual call (slot 10, +0x28, no stack argument; the mock object has its own MockVT; the original re-loads EAX from the stack afterwards), kind is set
// to 0; the tail is moved down with `rep movsd` + `rep movsb`, the freed records' kind bytes cleared and the size reduced. Ranges: size 0..8, first 0..size, count 0..size-first (count 0 takes the second exit).
// EAX = size-count on the first exit / the count on the second (full EAX).
#include "lab.h"
#include "../../src/engine/FUN_005dd130.cpp"

LAB_TEST(0x005DD130, 166, FUN_005dd130) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, void*);
    const Fn original = (Fn)0x005DD130;
    alignas(16) uint8_t vec[0x10];
    alignas(16) uint8_t data[0x48];
    alignas(16) uint8_t objs[8][0x10];
    alignas(16) uint8_t a1b[0x10];
    alignas(16) uint8_t a2b[0x10];
    lab::MockVT vt;
    vt.set(10, (void*)&lab::MockU32<10>::fn);
    lab::Scene sc;
    sc.add(vec, sizeof vec);
    sc.add(data, sizeof data);
    for (auto& o : objs) sc.add(o, sizeof o);
    sc.add(a1b, sizeof a1b);
    sc.add(a2b, sizeof a2b);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, vec, sizeof vec);
        lab::fill(c.rng, data, sizeof data);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        lab::fill(c.rng, a1b, sizeof a1b);
        lab::fill(c.rng, a2b, sizeof a2b);
        const uint32_t size = c.rng.below(9);
        const uint32_t first = c.rng.below(size + 1);
        const uint32_t cnt = (i % 5 == 0) ? 0u : c.rng.below(size - first + 1);
        lab::putp(vec, 0, data);
        lab::put32(vec, 8, size);
        lab::put32(a1b, 0, first);
        lab::put32(a2b, 0, cnt);
        for (uint32_t j = 0; j < 8; ++j) {
            const bool k4 = c.rng.below(2) == 0;
            data[j * 8 + 4] = k4 ? 4 : (uint8_t)(5 + c.rng.below(240));
            if (k4) lab::putp(data, j * 8, objs[j]);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(vec, nullptr, a1b, a2b); },
                  [&] { return h2::impl::FUN_005dd130(vec, nullptr, (uint32_t)(uintptr_t)a1b, (uint32_t)(uintptr_t)a2b); });
    }
}
