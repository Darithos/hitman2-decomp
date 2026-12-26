// Differential test: ZLoadGame_GetRefTabRaw_0042BAD0 (0x0042BAD0) against the original code: virtual calls only plus the rep movsd / rep movsb record copy.
//   tab (own mock vtable): slot 3 (no args; restarts the scripted sequence) and slot 1 (ONE stack arg, RET 4: logs it and returns a pointer into the destination block + 4, its
//         record destination is dst + 4*k, and the original copies to result - 4).
//   this (own mock vtable): slot 5 (RET 4, ONE arg = pointer into the caller's stack: first call = the record count A (0..4, 0 = the empty path), the mock writes TWO dwords there (the
//         original's room at &A is 8 bytes, the second dword lands in the D slot which slot 4 overwrites later); second call = dwords per record B (0..6), ONE dword (the arg slot)),
//         slot 4 (RET 8, TWO args (void** out, uint32 n): writes a pointer into the source block (or into the destination block: overlapping copies) into *out, logs n only: never stack addresses).
//   The mocks write through the pointers, so the post-state / log shows whether the reimplementation passed the right pointers and sizes; the destination block shows the copy.
//   EAX = the record count (full 32 bits compared).
#include "lab.h"
#include "../../src/game/ZLoadGame_GetRefTabRaw_0042BAD0.cpp"

namespace {
int g_calls5 = 0;
uint8_t* g_src = nullptr;
uint8_t* g_dst = nullptr;
void __fastcall M3(void* self, void*) { lab::rec(3, self); g_calls5 = 0; }
uint32_t __fastcall M5(void* self, void*, uint32_t* p) {                 // reads a dword from the stream into *p
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    if (g_calls5 == 0) { p[0] = (r >> 3) % 5; p[1] = lab::ret32(); }      // A (the count) + junk into the D slot (8 bytes of room)
    else p[0] = (r >> 3) % 7;                                             // B
    ++g_calls5;
    return lab::ret32();
}
uint32_t __fastcall M4(void* self, void*, uint32_t* out, uint32_t n) {   // GetPtrAndSkip(void** out, n)
    lab::rec(4, self, n);
    const uint32_t r = lab::ret32();
    uint8_t* p = (r & 3) == 0 ? g_dst + 4 * ((r >> 4) % 8) : g_src + 4 * ((r >> 4) % 8);   // sometimes inside the destination (overlap)
    *out = (uint32_t)(uintptr_t)p;
    return lab::ret32();
}
uint32_t __fastcall M1(void* self, void*, uint32_t v) {                  // append a record, return pointer + 4
    lab::rec(1, self, v);
    const uint32_t r = lab::ret32();
    return (uint32_t)(uintptr_t)(g_dst + 4 + 4 * ((r >> 4) % 8));
}
}

LAB_TEST(0x0042BAD0, 161, ZLoadGame_GetRefTabRaw_0042BAD0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042BAD0;
    lab::MockVT vtSelf, vtTab;
    vtSelf.set(5, (void*)&M5);
    vtSelf.set(4, (void*)&M4);
    vtTab.set(3, (void*)&M3);
    vtTab.set(1, (void*)&M1);
    alignas(16) uint8_t self[0x40], tab[0x40], src[0x80], dst[0x80];
    g_src = src;
    g_dst = dst;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    sc.add(src, sizeof src);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, dst, sizeof dst);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(tab, 0, vtTab.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, tab); }, [&] { return h2::impl::ZLoadGame_GetRefTabRaw_0042BAD0(self, nullptr, tab); });
    }
}
