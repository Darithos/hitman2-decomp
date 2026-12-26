// Differential test: FUN_0050e580 (0x0050E580, thiscall, two stack arguments, RET 8, x87 float store). Global fixture g_pSysInterface (lab::SysIf). 0x00424330 (site 0x0050E598, __thiscall, one
// stack argument) returns the object `o`; its slot 33 (two stack arguments: the frame buffers A / B; the mock FILLS the whole 0x30-byte region: B 12 bytes, A 36 bytes, with scripted bytes
// including float special values and signalling NaNs) and slot 115 (one stack argument, returns AL set / clear / junk upper bits) are mocked; 0x0050E3E0 (site 0x0050E5D3, three stack arguments
// o / A / B, RET 12, ECX = this) logs the argument values and the CONTENT of both buffers and then REWRITES them (so the copy to `out` reads the adjusted frame). Pointer values are never logged
// (stack addresses differ between the runs). The post-state compares `out` (12 bytes: the first float went through fld/fstp, so a signalling NaN is quieted) and EAX (= out).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0050e580.cpp"

namespace {
void fillBuf(uint8_t* p, size_t n) {
    for (size_t i = 0; i + 4 <= n; i += 4) {
        const uint32_t x = lab::ret32();
        const uint32_t v = ((x & 3) == 0) ? 0x7FA00000u + (lab::ret32() & 0xFFFF) : (x & 3) == 1 ? 0xFFA00001u : lab::ret32();   // signalling NaNs and random bits
        std::memcpy(p + i, &v, 4);
    }
}
uint32_t __fastcall M33(void* self, void*, uint8_t* A, uint8_t* B) {
    fillBuf(B, 12);
    fillBuf(A, 36);
    lab::rec(33, self);
    return lab::ret32();
}
uint32_t __fastcall M115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    const uint32_t x = lab::ret32();
    return (x & 1) ? ((x & 0xFFFFFF00u) | 1u) : (x & 0xFFFFFF00u);
}
uint32_t __fastcall M3E0(void* self, void*, void* o, uint8_t* A, uint8_t* B) {
    uint32_t w[12];
    std::memcpy(w, B, 12);
    std::memcpy(w + 3, A, 36);
    lab::rec(0x0050E3E0, self, reinterpret_cast<uint32_t>(o), w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], w[8], w[9], w[10], w[11]);
    fillBuf(B, 12);
    return lab::ret32();
}
uint8_t* g_o = nullptr;
uint32_t __fastcall M4330(void* ecx, void*, uint32_t a) { lab::rec(0x00424330u, ecx, a); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_o)); }
} // namespace

LAB_TEST(0x0050E580, 120, FUN_0050e580) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0050E580;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M4330);
    cm.mock(0x0050E3E0, (void*)&M3E0);
    cm.sites({0x0050E598, 0x0050E5D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t o[0x100];
    alignas(16) uint8_t out[0x20];
    g_o = o;
    lab::MockVT vtO;
    vtO.set(33, (void*)&M33);
    vtO.set(115, (void*)&M115);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sc.add(out, sizeof out);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, out, sizeof out);
        sys.fill(c.rng);
        lab::putp(o, 0, vtO.slot);
        const uint32_t id = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, out) - static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)); },
                  [&] { return h2::impl::FUN_0050e580(self, nullptr, id, out) - static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)); });
    }
}
