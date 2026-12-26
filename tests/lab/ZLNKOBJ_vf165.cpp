// Differential test: ZLNKOBJ_vf165 (0x0047CDD0) against the original code. Lab v2: all eleven direct calls are mocked (tests/lab/callmock.h), vf170 is a vtable mock.
// The callees are __fastcall helpers working on 12-byte vectors that live on the STACK of the function under test, so every mock writes exactly the 3 floats the real callee
// writes and logs the vectors it receives BY VALUE (addresses differ between the two runs): a wrong source/destination pointer, a wrong argument order or a reused buffer shows
// up in the call log. 0x0044FDA0 returns a double in ST0 with offsets of 1e-12 around multiples of 0.25 (they round to the same float): the original rounds on the store
// to its float local before the compare, so an implementation that compares the unrounded value is caught. 0x0047D0A0 is a real |x| (stdcall, float in ST0).
#include <limits>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf165.cpp"

namespace {
uint8_t* g_A = nullptr;
uint8_t* g_B = nullptr;
uint32_t rndBits() {                                       // a scripted float: mostly in [-2, 2], sometimes a special value (zero, +-1, NaN, inf, ...)
    const uint32_t r = lab::ret32();
    if ((r & 15u) == 0) return lab::specialF32(lab::g_env.ret);
    const float f = lab::g_env.ret.f(-2.0f, 2.0f);
    uint32_t b; std::memcpy(&b, &f, 4);
    return b;
}
uint32_t __fastcall M47CF90(void* self, void*) { lab::rec(0x0047CF90, self); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_A)); }
uint32_t __fastcall Slot170(void* self, void*) { lab::rec(170, self); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_B)); }
void __fastcall M45B1D0(void* dst, const void* src) {      // copies 12 bytes (as the real routine does) and logs the source
    lab::rec(0x0045B1D0, nullptr, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src)), lab::get32(src, 0), lab::get32(src, 4), lab::get32(src, 8));
    std::memcpy(dst, src, 12);
}
void __fastcall M47CFA0(uint32_t* out, const uint32_t* p0, const void* m) {
    lab::rec(0x0047CFA0, nullptr, p0[0], p0[1], p0[2], static_cast<uint32_t>(reinterpret_cast<uintptr_t>(m)));
    for (int k = 0; k < 3; ++k) out[k] = rndBits();
}
void __fastcall M47D020(uint32_t* out, const void* t) {
    lab::rec(0x0047D020, nullptr, out[0], out[1], out[2], static_cast<uint32_t>(reinterpret_cast<uintptr_t>(t)));
    for (int k = 0; k < 3; ++k) out[k] = rndBits();
}
void __fastcall M47D060(uint32_t* v, const uint32_t* point, const uint32_t* out) {
    lab::rec(0x0047D060, nullptr, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(point)), point[0], point[1], point[2], out[0], out[1], out[2]);
    for (int k = 0; k < 3; ++k) v[k] = rndBits();
}
void __fastcall M47CF20(uint32_t* v, const void* m) {
    lab::rec(0x0047CF20, nullptr, v[0], v[1], v[2], static_cast<uint32_t>(reinterpret_cast<uintptr_t>(m)));
    for (int k = 0; k < 3; ++k) v[k] = rndBits();
}
float __stdcall M47D0A0(uint32_t bits) {                   // fabs(float): `and eax,0x7FFFFFFF ; fld dword`
    lab::rec(0x0047D0A0, nullptr, bits);
    const uint32_t m = bits & 0x7FFFFFFFu;
    float f; std::memcpy(&f, &m, 4);
    return f;
}
double __fastcall M44FDA0(const uint32_t* v, void*) {
    lab::rec(0x0044FDA0, nullptr, v[0], v[1], v[2]);
    const uint32_t r = lab::ret32();
    if ((r & 63u) == 0) return std::numeric_limits<double>::quiet_NaN();
    const int k = static_cast<int>((r >> 6) % 8u) - 1;          // -1 .. 6
    const int off = static_cast<int>((r >> 10) % 3u) - 1;       // -1, 0, +1
    return k * 0.25 + off * 1e-12;
}
} // namespace

LAB_TEST(0x0047CDD0, 322, ZLNKOBJ_vf165) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0047CDD0;
    lab::MockVT vt;
    vt.set(170, (void*)&Slot170);
    lab::CallMocks cm;
    cm.mock(0x0047CF90, (void*)&M47CF90);
    cm.mock(0x0045B1D0, (void*)&M45B1D0);
    cm.mock(0x0047CFA0, (void*)&M47CFA0);
    cm.mock(0x0047D020, (void*)&M47D020);
    cm.mock(0x0047D060, (void*)&M47D060);
    cm.mock(0x0047CF20, (void*)&M47CF20);
    cm.mock(0x0047D0A0, (void*)&M47D0A0);
    cm.mock(0x0044FDA0, (void*)&M44FDA0);
    cm.sites({0x0047CDDC, 0x0047CE32, 0x0047CE47, 0x0047CE5E, 0x0047CE73, 0x0047CE82, 0x0047CE95, 0x0047CE9E, 0x0047CEB1, 0x0047CEC4, 0x0047CEE3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t A[6 * 0x30];
    alignas(16) uint8_t B[6 * 0x30];
    alignas(16) uint8_t point[0x10];
    g_A = A;
    g_B = B;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(A, sizeof A);
    sc.add(B, sizeof B);
    sc.add(point, sizeof point);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, A, sizeof A);
        lab::fill(c.rng, B, sizeof B);
        lab::fill(c.rng, point, sizeof point);
        lab::putp(self, 0, vt.slot);
        lab::put32(self, 0x20, 2 + c.rng.below(4));                              // entries 2 .. count-1 (0..3 iterations)
        for (int n = 0; n < 6; ++n) {
            for (int k = 0; k < 3; ++k) {
                lab::putF(B + n * 0x30, 4 * k, c.rng.f(-2.0f, 2.0f));             // P0
                lab::putF(B + n * 0x30 + 0x10, 4 * k, c.rng.f(0.3f, 3.0f));         // P1: positive half extents
            }
            if (c.rng.below(14) == 0) lab::put32(B + n * 0x30 + 0x10, 4 * c.rng.below(3), lab::specialF32(c.rng));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, point); }, [&] { return h2::impl::ZLNKOBJ_vf165(self, nullptr, point); });
    }
}
