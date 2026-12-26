// Differential test: FUN_0046f590 (0x0046F590, __thiscall, TWO stack arguments first / last (char pointers), RET 8, returns this) against the original code. `this` is a 12-byte header {b0 begin, b1 end, b2 capacity end}
// over the buffer `strBuf`; first / last point into `srcBuf`. Direct callees (sites 0x0046F5EE alloc, 0x0046F612 / 0x0046F663 memmove, 0x0046F636 free): 0x005C9380 (thiscall RET 4) returns `newBuf` and logs this + size;
// 0x005A1EF0 (the CRT memmove, cdecl, three stack dwords) logs dst / src / n and REALLY moves the bytes (so the byte loop, the terminator and the first byte are checked in the post-state); 0x005C93B0 (thiscall RET 8)
// logs this + both arguments. Cases: first == last; fits (the memmove path, with the byte terminator and first byte stores); grows with an old buffer (copy loop + free); grows from a null buffer (b0 == 0: no free).
// Not driven (the original stores a byte at 0xFFFFFFFF after it): the newcap == 0 wrap. EAX (= this) compared in full; PC 24/53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0046f590.cpp"

namespace {
uint8_t* g_nbNew = nullptr;
uint32_t __fastcall nb_Malloc(void* self, void*, uint32_t sz) { lab::rec(0x005C9380, self, sz); return (uint32_t)(uintptr_t)g_nbNew; }
uint32_t __cdecl nb_Move(uint32_t d, uint32_t s, uint32_t n) {
    lab::rec(0x005A1EF0, nullptr, d, s, n);
    if (n < 0x400) memmove((void*)(uintptr_t)d, (const void*)(uintptr_t)s, n);
    return d;
}
} // namespace

LAB_TEST(0x0046F590, 252, FUN_0046f590) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint8_t*, const uint8_t*);
    const Fn original = (Fn)0x0046F590;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&nb_Malloc);
    cm.mock(0x005A1EF0, (void*)&nb_Move);
    cm.mock(0x005C93B0, (void*)&lab::MockU32<0x005C93B0, uint32_t, uint32_t>::fn);
    cm.sites({0x0046F5EE, 0x0046F612, 0x0046F636, 0x0046F663});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], strBuf[0x180], srcBuf[0x100], newBuf[0x200];
    g_nbNew = newBuf;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strBuf, sizeof strBuf);
    sc.add(srcBuf, sizeof srcBuf);
    sc.add(newBuf, sizeof newBuf);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strBuf, sizeof strBuf);
        lab::fill(c.rng, srcBuf, sizeof srcBuf);
        lab::fill(c.rng, newBuf, sizeof newBuf);
        const uint32_t mode = c.rng.below(8);
        const uint32_t size = c.rng.below(24), n = 1 + c.rng.below(24);
        uint32_t b0 = (uint32_t)(uintptr_t)strBuf + c.rng.below(8), b1 = b0 + size, b2;
        const uint8_t* first = srcBuf + c.rng.below(32);
        const uint8_t* last = first + n;
        if (mode == 0) last = first;
        if (mode <= 3) b2 = b0 + size + n + c.rng.below(10) + 1;                   // fits: cap = b2 - b0 - 1 >= size + n
        else if (mode <= 6) b2 = b0 + 1 + c.rng.below(size + n);                   // grows: cap < size + n
        else { b0 = 0; b1 = 0; b2 = 1 + c.rng.below(4); last = first + b2 + c.rng.below(10); }   // grows from a null buffer (no free)
        lab::put32(self, 0, b0);
        lab::put32(self, 4, b1);
        lab::put32(self, 8, b2);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, first, last); }, [&] { return h2::impl::FUN_0046f590(self, nullptr, first, last); });
    }
}
