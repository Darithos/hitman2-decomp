// Differential test: FUN_005f2d50 (0x005F2D50, __thiscall: ECX = this, ONE stack argument p, RET 4; 302 bytes) against the original.
// Size 302 checked with capstone over the exe bytes: recursive descent from 0x005F2D50 has no branch; the last instruction `ret 4` at 0x005F2E7B
// ends at 0x005F2E7E; nop padding follows up to the next function.
// this: a 0x6400-byte block; only the unaligned dword at +0x63BD (the source handle) is read; it is random per case.
// p: 0xB0 random bytes; +0x9C / +0xA0 (the two x87 products) take special patterns: 0, -0, 1, denormals, +-inf, quiet and signalling NaNs,
// FLT_MAX, random.
// Mocks: the two .data function pointers (globals 0x006CD16C, 0x006CD148, declared) point at __cdecl mocks (the original's caller pops) that
// log the source, the parameter and the value (the vector mock logs the 3 dwords behind its pointer: the pointer itself is a stack address);
// both return random EAX. 0x005C1EF0 (site 0x005F2D97, __thiscall, RET 4 from its bytes, reads ECX) logs its float argument and the vector at
// ECX, then writes 3 random dwords into it (the real callee scales that vector in place: it writes the same 12 bytes).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f2d50.cpp"

namespace {
uint32_t __cdecl vdi5f2d50_Vec(uint32_t src, uint32_t param, const uint32_t* v) {
    lab::rec(0x006CD16C, nullptr, src, param, v[0], v[1], v[2]);
    return lab::ret32();
}
uint32_t __cdecl vdi5f2d50_Scl(uint32_t src, uint32_t param, uint32_t val) {
    lab::rec(0x006CD148, nullptr, src, param, val);
    return lab::ret32();
}
uint32_t __fastcall vdi5f2d50_Scale(void* self, void*, uint32_t f) {
    uint32_t* v = (uint32_t*)self;
    lab::rec(0x005C1EF0, nullptr, f, v[0], v[1], v[2]);
    v[0] = lab::ret32();
    v[1] = lab::ret32();
    v[2] = lab::ret32();
    return lab::ret32();
}
uint32_t vdi5f2d50_Special(lab::Rng& r) {
    static const uint32_t k[] = {0x00000000u, 0x80000000u, 0x3F800000u, 0x00000001u, 0x807FFFFFu, 0x7F800000u, 0xFF800000u,
                                 0x7FC00000u, 0xFFC12345u, 0x7F800001u, 0xFFA00000u, 0x7F7FFFFFu, 0x42C80000u, 0xC4FA0000u};
    return (r.below(3) == 0) ? r.u32() : k[r.below(sizeof k / sizeof k[0])];
}
typedef uint32_t(__thiscall* vdi5f2d50_Fn)(void*, const void*);
} // namespace

LAB_TEST(0x005F2D50, 302, FUN_005f2d50) {
    lab::CallMocks cm;
    cm.mock(0x005C1EF0, (void*)&vdi5f2d50_Scale);
    cm.sites({0x005F2D97});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x6400];
    alignas(16) uint8_t p[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    sc.global(0x006CD148, 4);
    sc.global(0x006CD16C, 4);
    memset(self, 0, sizeof self);
    int nNaN = 0;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self + 0x63B0, 0x20);
        lab::fill(c.rng, p, sizeof p);
        lab::put32(p, 0x9C, vdi5f2d50_Special(c.rng));
        lab::put32(p, 0xA0, vdi5f2d50_Special(c.rng));
        if ((lab::get32(p, 0x9C) & 0x7F800000u) == 0x7F800000u && (lab::get32(p, 0x9C) & 0x7FFFFFu)) ++nNaN;
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006CD16C, (uint32_t)(uintptr_t)&vdi5f2d50_Vec);
        sc.setG<uint32_t>(0x006CD148, (uint32_t)(uintptr_t)&vdi5f2d50_Scl);
        lab::Both(c, sc, c.rng.u32(), [&] { return ((vdi5f2d50_Fn)0x005F2D50)(self, p); },
                  [&] { return h2::impl::FUN_005f2d50(self, nullptr, p); });
    }
    printf("LABNOTE 005F2D50 NaN cases at +0x9C: %d\n", nNaN);
}
