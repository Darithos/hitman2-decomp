// Differential test: FUN_0041b5b0 (0x0041B5B0, __thiscall, three stack arguments, RET 0xC) against the original. Direct callees mocked: strrchr 0x005A0E90 (cdecl, two arguments; returns null or a
// position inside the path, scripted; at 0x0041B5C9), malloc 0x005A0D7B (cdecl, one argument, returns a pointer into a test heap block; at 0x0041B5E8: the requested size is logged = strlen+1,
// which the repne scasb loop computes) and 0x0041ACA0 (thiscall, one argument, RET 4; at 0x0041B609). Virtual slots 57 and 56 (vtable 0xE4 / 0xE0) of `this` are mocked with no argument.
// The path strings have random non-NUL bytes (0..60) and are NUL terminated; the record pointer sits 0x40 bytes into its block (the function writes rec-0x18 and rec-0x14); the copy buffer
// and the record block are compared as object memory. EAX = the rec argument in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041b5b0.cpp"

namespace {
const char* sl_path = nullptr;      // the path argument of the current case (the strrchr mock returns a position inside it)
uint8_t* sl_heap = nullptr;
uint32_t __cdecl sl_strrchr(const char* s, uint32_t ch) {
    lab::rec(0x005A0E90u, nullptr, (uint32_t)(uintptr_t)s, ch);
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return 0u;
    uint32_t len = 0;
    while (s[len]) ++len;
    return len == 0 ? 0u : (uint32_t)(uintptr_t)(s + (r >> 8) % len);
}
uint32_t __cdecl sl_malloc(uint32_t n) {
    lab::rec(0x005A0D7Bu, nullptr, n);
    return (uint32_t)(uintptr_t)(sl_heap + 4 * (lab::ret32() % 8));
}
} // namespace

LAB_TEST(0x0041B5B0, 113, FUN_0041b5b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, const char*, uint32_t);
    const Fn original = (Fn)0x0041B5B0;
    lab::CallMocks cm;
    cm.mock(0x005A0E90, (void*)&sl_strrchr);
    cm.mock(0x005A0D7B, (void*)&sl_malloc);
    cm.mock(0x0041ACA0, (void*)&lab::MockU32<0x0041ACA0, uint32_t>::fn);
    cm.sites({0x0041B5C9, 0x0041B5E8, 0x0041B609});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t recBlk[0x100];
    alignas(16) uint8_t heap[0x100];
    alignas(16) uint8_t str[0x100];
    lab::MockVT vt;
    vt.set(57, (void*)&lab::MockU32<57>::fn);
    vt.set(56, (void*)&lab::MockU32<56>::fn);
    sl_heap = heap;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recBlk, sizeof recBlk);
    sc.add(heap, sizeof heap);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recBlk, sizeof recBlk);
        lab::fill(c.rng, heap, sizeof heap);
        lab::putp(self, 0, vt.slot);
        uint32_t len = c.rng.below(61);
        if (i % 9 == 0) len = 0;
        for (uint32_t k = 0; k < len; ++k) str[k] = (uint8_t)(1 + c.rng.below(255));
        str[len] = 0;
        void* const rec = recBlk + 0x40;
        const uint32_t tag = c.rng.u32();
        const char* path = reinterpret_cast<const char*>(str);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rec, path, tag); }, [&] { return h2::impl::FUN_0041b5b0(self, nullptr, rec, path, tag); });
    }
}
