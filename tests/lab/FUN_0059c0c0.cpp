// Differential test: FUN_0059c0c0 (0x0059C0C0). __thiscall, three stack arguments (a1, a2 = pointer to three 16-bit words, a3), RET 0xC. Five direct calls mocked: 0x0059C020 (ECX = the 0x1C-byte object
// R in the original's frame, 2 pointer args to the 12-byte triples Q / P: the mock logs the 6 dwords behind them and WRITES the whole 28 bytes of R), 0x0059C2E0 / 0x0059C360 / 0x0059C3F0
// (ECX = a 12-byte object, 2 value args: logs both, writes the 12 bytes), 0x0059B8E0 (ECX = this, 5 stack args: the four frame pointers and 1; the mock logs the bytes behind each pointer, because the
// stack addresses differ between the two runs, and returns a scripted full EAX). Words are driven through 0, 0xFFFF and random values (the +1 carries into bit 16). Full EAX compared. FNLAB_PC 24 / 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0059c0c0.cpp"

namespace {
void t0c0_bytes(const void* p, size_t n) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    for (size_t i = 0; i + 4 <= n; i += 4) { uint32_t v; memcpy(&v, b + i, 4); lab::g_env.log.push_back(v); }
}
void t0c0_fill(void* p, size_t n) {
    uint8_t* b = static_cast<uint8_t*>(p);
    for (size_t i = 0; i + 4 <= n; i += 4) { const uint32_t v = lab::ret32(); memcpy(b + i, &v, 4); }
}
uint32_t __fastcall t0c0_M020(void* ecxIn, void*, const void* q, const void* p) {
    lab::rec(0x0059C020, nullptr);
    t0c0_bytes(q, 12);
    t0c0_bytes(p, 12);
    t0c0_fill(ecxIn, 0x1C);
    return lab::ret32();
}
template <unsigned A> uint32_t __fastcall t0c0_Mctor(void* ecxIn, void*, uint32_t x, uint32_t y) {
    lab::rec(A, nullptr, x, y);
    t0c0_fill(ecxIn, 12);
    return lab::ret32();
}
uint32_t __fastcall t0c0_M8E0(void* ecxIn, void*, const void* r, const void* s, const void* t, const void* u, uint32_t one) {
    lab::rec(0x0059B8E0, ecxIn, one);
    t0c0_bytes(r, 0x1C);
    t0c0_bytes(s, 12);
    t0c0_bytes(t, 12);
    t0c0_bytes(u, 12);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0059C0C0, 148, FUN_0059c0c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const void*, uint32_t);
    const Fn original = (Fn)0x0059C0C0;
    lab::CallMocks cm;
    cm.mock(0x0059C020, (void*)&t0c0_M020);
    cm.mock(0x0059C2E0, (void*)&t0c0_Mctor<0x0059C2E0>);
    cm.mock(0x0059C360, (void*)&t0c0_Mctor<0x0059C360>);
    cm.mock(0x0059C3F0, (void*)&t0c0_Mctor<0x0059C3F0>);
    cm.mock(0x0059B8E0, (void*)&t0c0_M8E0);
    cm.sites({0x0059C100, 0x0059C113, 0x0059C11E, 0x0059C129, 0x0059C146});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint16_t words[8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(words, sizeof words);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 8; ++k) {
            const uint32_t r = c.rng.u32();
            words[k] = (r & 3) == 0 ? 0xFFFFu : (r & 3) == 1 ? 0u : (uint16_t)(r >> 8);
        }
        const uint32_t a1 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, words, a3); },
                  [&] { return h2::impl::FUN_0059c0c0(self, nullptr, a1, words, a3); });
    }
}
