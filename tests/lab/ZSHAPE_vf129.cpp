// Differential test: ZSHAPE_vf129 (0x0044F840) against the original code. Mocks:
//   vtable slot 138 (0x228): (out, tBits) -> fills the 12-byte result buffer with scripted dwords; logs this + the t argument (raw bits)
//   vtable slot 34  (0x88) : (vec)        -> logs the 12 bytes it is given (so the buffer pointer and the content filled by slot 138 are checked), rewrites them
//   direct call 0x005C1E70 (custom register convention: ECX = the 12-byte buffer, EDX = the caller's point pointer, result in ST0): a __fastcall(ecx, edx) mock that
//               logs the pointer EDX and the 12 bytes at ECX and returns a scripted float from a small palette (ties with earlier results, NaN, infinities, > 1e38)
// The result is left in ST0 (the best t as a float); it is read as a double on both sides and the FULL 64 bits are compared.
// dt is chosen so the loop always ends (0.03 .. 1.5, plus >= 1, <= -1, NaN, +-infinity and huge values that end it at once or after two steps); dt in (-1, 0] would loop forever
// in the original too. Run at 24, 53 and 64-bit precision control (FNLAB_PC): the x87 arithmetic is executed with the same instructions in both versions.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHAPE_vf129.cpp"

namespace {
uint32_t __fastcall Slot138(void* self, void*, uint32_t* out, uint32_t tBits) {
    lab::rec(138, self, tBits);
    out[0] = lab::ret32(); out[1] = lab::ret32(); out[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall Slot34(void* self, void*, uint32_t* v) {
    lab::rec(34, self, v[0], v[1], v[2]);
    v[0] = lab::ret32(); v[1] = lab::ret32(); v[2] = lab::ret32();
    return lab::ret32();
}
float __fastcall Mock5C1E70(const uint32_t* a, const uint32_t* b) {
    lab::rec(0x005C1E70, nullptr, (uint32_t)(uintptr_t)b, a[0], a[1], a[2]);
    static const uint32_t palette[] = {0x3F800000u, 0x40000000u, 0x40400000u, 0x3F000000u, 0x00000000u, 0x80000000u, 0x7E967699u, 0x7E967698u, 0x7E96769Au,
                                       0x7F800000u, 0x7FC00000u, 0x7FA00000u, 0xFF800000u, 0x7F7FFFFFu, 0x00000001u};
    const uint32_t k = lab::ret32();
    uint32_t bits;
    switch (k & 3u) {
        case 0: bits = palette[(k >> 2) % (sizeof palette / sizeof palette[0])]; break;
        case 1: bits = lab::ret32(); break;
        default: bits = lab::u32Of(lab::g_env.ret.f(0.0f, 4.0f)); break;
    }
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
uint64_t bitsOf(double d) { uint64_t u; memcpy(&u, &d, 8); return u; }
uint32_t floatBits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
} // namespace

LAB_TEST(0x0044F840, 199, ZSHAPE_vf129) {
    typedef double(__thiscall * Fn)(void*, uint32_t, const void*, uint32_t);
    const Fn original = (Fn)0x0044F840;
    lab::MockVT vt;
    vt.set(138, (void*)&Slot138);
    vt.set(34, (void*)&Slot34);
    lab::CallMocks cm;
    cm.mock(0x005C1E70, (void*)&Mock5C1E70);
    cm.sites({0x0044F8CA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t point[16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(point, sizeof point);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, point, sizeof point);
        lab::putp(self, 0, vt.slot);
        uint32_t dt;
        switch (c.rng.below(14)) {
            case 0: dt = 0x3E800000u; break;                                                 // 0.25: the sum lands exactly on 1.0
            case 1: dt = floatBits(0.3f); break;
            case 2: dt = floatBits(1.0f / 3.0f); break;
            case 3: dt = floatBits(0.1f); break;
            case 4: dt = floatBits(1.0f + c.rng.f(0.0f, 2.0f)); break;                       // >= 1: -dt < 1 but the second sum clamps
            case 5: dt = floatBits(-1.0f - c.rng.f(0.0f, 3.0f)); break;                      // <= -1: the entry test fails at once
            case 6: { static const uint32_t k[] = {0x7FC00000u, 0x7FA00000u, 0xFFC00000u, 0x7F800000u, 0xFF800000u, 0x7E967699u, 0x7149F2CAu, 0x80000000u ^ 0x3F800000u}; dt = k[c.rng.below(8)]; break; }
            case 7: dt = floatBits(1.0f); break;
            default: dt = floatBits(c.rng.f(0.03f, 0.7f)); break;
        }
        const void* pt = (c.rng.below(4) == 0) ? (const void*)point : (const void*)(point + 4 * c.rng.below(2));
        const uint32_t arg1 = c.rng.u32();                                                   // the first stack argument is never read (its slot is reused)
        uint64_t bo = 0, bm = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const double r = original(self, arg1, pt, dt); bo = bitsOf(r); return (uint32_t)bo; },
                  [&] { const double r = (double)h2::impl::ZSHAPE_vf129(self, nullptr, arg1, pt, dt); bm = bitsOf(r); return (uint32_t)bm; });
        c.eq32((uint32_t)(bo >> 32), (uint32_t)(bm >> 32), "ST0 high dword");
    }
}
