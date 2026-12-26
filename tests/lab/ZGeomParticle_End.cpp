// Differential test: ZGeomParticle_End (0x004B34C0, __thiscall, no stack argument, plain RET; x87) against the original code.
// geom (this[0x6E]) is a mock object: slot 70 (3 args) fills the 0x58-byte X buffer with scripted bytes (X[0] zero a third of the time: both branches), slot 33 (2 args)
// fills M (36 bytes) and Y (12 bytes) with scripted floats and logs the distance M - Y (0x6C in the original's frame), slot 9 returns a second mock object whose
// slot 39 (2 args) logs the distance and the bytes of M and Y, slot 32 (2 args) the same. 0x005C2080 (register convention ECX = destination, EDX = source, plain RET)
// is a __fastcall mock that logs EDX - ECX distance and the 36 source bytes and copies them like the real one. 0x005CA480 (thiscall RET 20) logs ECX, the bytes of Y,
// the P / Q pointers, this[0x114] and the float bits, and returns a scripted EAX. Floats are scripted values with specials (0, -0, 1, NaN, inf, denormal) mixed in;
// this[0x120] is a random int. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGeomParticle_End.cpp"

namespace {
uint8_t* s_uie34c0_r;
uint32_t uie34c0_F() {
    static const uint32_t sp[] = {0u, 0x80000000u, 0x3F800000u, 0x7FC00000u, 0x7F800000u, 0xFF800000u, 0x00000001u, 0x00400000u, 0xC2C80000u};
    const uint32_t k = lab::ret32();
    if (k % 13 == 0) return sp[(k >> 8) % (sizeof sp / sizeof sp[0])];
    const float f = lab::retF();
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
uint32_t __fastcall uie34c0_V70(void* self, void*, uint32_t a, uint8_t* x, uint32_t b) {
    lab::rec(70, self, a, b, x[0]);
    for (int i = 0; i < 0x58; i += 4) { const uint32_t v = uie34c0_F(); memcpy(x + i, &v, 4); }
    x[0] = (lab::ret32() % 3) ? (uint8_t)(lab::ret32() | 1) : 0;
    return lab::ret32();
}
uint32_t __fastcall uie34c0_V33(void* self, void*, uint8_t* m, uint8_t* y) {
    lab::rec(33, self, (uint32_t)(m - y));
    for (int i = 0; i < 0x24; i += 4) { const uint32_t v = uie34c0_F(); memcpy(m + i, &v, 4); }
    for (int i = 0; i < 0x0C; i += 4) { const uint32_t v = uie34c0_F(); memcpy(y + i, &v, 4); }
    return lab::ret32();
}
void uie34c0_LogMY(uint32_t slot, void* self, const uint8_t* m, const uint8_t* y) {
    lab::rec(slot, self, (uint32_t)(m - y));
    for (int i = 0; i < 0x24; ++i) lab::g_env.log.push_back(m[i]);
    for (int i = 0; i < 0x0C; ++i) lab::g_env.log.push_back(y[i]);
}
uint32_t __fastcall uie34c0_V39(void* self, void*, uint8_t* m, uint8_t* y) { uie34c0_LogMY(39, self, m, y); return lab::ret32(); }
uint32_t __fastcall uie34c0_V32(void* self, void*, uint8_t* m, uint8_t* y) { uie34c0_LogMY(32, self, m, y); return lab::ret32(); }
uint32_t __fastcall uie34c0_V9(void* self, void*) { lab::rec(9, self); return (uint32_t)(uintptr_t)s_uie34c0_r; }
uint32_t __fastcall uie34c0_M2080(uint8_t* dst, const uint8_t* src) {
    lab::rec(0x005C2080, nullptr, (uint32_t)(dst - src));
    for (int i = 0; i < 0x24; ++i) lab::g_env.log.push_back(src[i]);
    memcpy(dst, src, 0x24);
    return 0;
}
uint32_t __fastcall uie34c0_MA480(void* ecx, void*, const uint8_t* y, void* p, void* q, uint32_t a4, uint32_t f) {
    lab::rec(0x005CA480, ecx, p, q, a4, f);
    for (int i = 0; i < 0x0C; ++i) lab::g_env.log.push_back(y[i]);
    return lab::ret32();
}
__declspec(noinline) void uie34c0_Clear() { __asm { fnclex } }
} // namespace

LAB_TEST(0x004B34C0, 461, ZGeomParticle_End) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B34C0;
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&uie34c0_M2080);
    cm.mock(0x005CA480, (void*)&uie34c0_MA480);
    cm.sites({0x004B35BF, 0x004B367E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtG, vtR;
    vtG.set(70, (void*)&uie34c0_V70);
    vtG.set(33, (void*)&uie34c0_V33);
    vtG.set(9, (void*)&uie34c0_V9);
    vtG.set(32, (void*)&uie34c0_V32);
    vtR.set(39, (void*)&uie34c0_V39);
    alignas(16) uint8_t self[0x180];
    alignas(16) uint8_t geom[0x20];
    alignas(16) uint8_t robj[0x20];
    s_uie34c0_r = robj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sc.add(robj, sizeof robj);
    static const uint32_t sp[] = {0u, 0x80000000u, 0x3F800000u, 0x7FC00000u, 0x7F800000u, 0x00000001u, 0xBF000000u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, robj, sizeof robj);
        lab::putp(self, 0x6E, geom);
        lab::putp(geom, 0, vtG.slot);
        lab::putp(robj, 0, vtR.slot);
        for (int k = 0; k < 6; ++k) {
            uint32_t v;
            if (c.rng.below(10) == 0) v = sp[c.rng.below(sizeof sp / sizeof sp[0])];
            else { const float f = c.rng.f(-100.0f, 100.0f); memcpy(&v, &f, 4); }
            lab::put32(self, 0x145 + 4 * k, v);
        }
        if (c.rng.below(8) == 0) lab::put32(self, 0x120, 0);
        uie34c0_Clear();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGeomParticle_End(self, nullptr); });
    }
}
