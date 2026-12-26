// Differential test: FUN_005f9680 (0x005F9680, count the entries of a handle-pool chain) against the original code (__thiscall, one stack argument, RET 4; EAX = the count). Read-only, no calls.
// Chains of 0..6 entries are built in a pool block (the link of an entry is the second dword of the entry, terminated by 0 or by 0x80000000); `first` is also driven with 0 and 0x80000000.
// The path `lea edx,[ecx+edx*8+8] ; test edx,edx ; jz` (pointer wrapped to 0) is driven with a bogus `this` that is never dereferenced (0xFFFFFFF0, first = 1).
#include "lab.h"
#include "../../src/engine/FUN_005f9680.cpp"

LAB_TEST(0x005F9680, 63, FUN_005f9680) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F9680;
    alignas(16) uint8_t pool[0x400];
    lab::Scene sc;
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, pool, sizeof pool);
        const uint32_t len = c.rng.below(7);
        uint32_t nodes[6];
        for (uint32_t n = 0; n < len;) {                                    // distinct indices 1..0x3E (0 and 0x80000000 end a chain)
            const uint32_t v = 1 + c.rng.below(0x3E);
            bool dup = false;
            for (uint32_t m = 0; m < n; ++m) dup |= (nodes[m] == v);
            if (!dup) nodes[n++] = v;
        }
        uint32_t first;
        if (len == 0) {
            first = c.rng.coin() ? 0u : 0x80000000u;
        } else {
            first = nodes[0];
            const uint32_t term = c.rng.coin() ? 0u : 0x80000000u;
            for (uint32_t n = 0; n < len; ++n) lab::put32(pool, nodes[n] * 8 + 0xC, n + 1 < len ? nodes[n + 1] : term);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pool, first); }, [&] { return h2::impl::FUN_005f9680(pool, nullptr, first); });
    }
    // this + first*8 + 8 wraps to 0: returns 0 before anything is read
    lab::Scene empty;
    void* const bogus = reinterpret_cast<void*>(static_cast<uintptr_t>(0xFFFFFFF0u));
    lab::Both(c, empty, 1, [&] { return original(bogus, 1u); }, [&] { return h2::impl::FUN_005f9680(bogus, nullptr, 1u); });
}
