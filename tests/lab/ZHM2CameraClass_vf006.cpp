// Differential test: ZHM2CameraClass_vf006 (0x004ED490) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf). Direct calls mocked: 0x00435940 (the base load: only AL is
// tested, the early path returns its full EAX; AL = 0 about a third of the time, upper bits random), 0x0042BDE0 twice (the stream read: a __thiscall with ONE stack argument, the destination pointer;
// the FIRST call's destination is the original's own stack argument slot, so the mock logs a pointer only when it points into the test objects and writes 4 scripted bytes: the value read back is
// passed to 0x00424330 and compared by value), and 0x00424330 (full EAX, stored at this+0x19A, `mov al,1` replaces its low byte in the returned EAX). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2CameraClass_vf006.cpp"

namespace {
uint8_t* g_lo = nullptr;
uint8_t* g_hi = nullptr;
uint32_t __fastcall M435940(void* self, void*, void* stream) {
    lab::rec(0x00435940, self, stream);
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return r & 0xFFFFFF00u;                                    // AL = 0: the function returns this EAX
    return (r & 0xFFFFFF00u) | (1u + (r >> 8) % 255u);                         // AL non-zero (any value), upper bits random
}
uint32_t __fastcall M42BDE0(void* self, void*, void* dst) {
    uint8_t* p = (uint8_t*)dst;
    const bool inObjects = p >= g_lo && p < g_hi;                              // an object field (same address in both runs) or a stack slot (differs: log a marker)
    lab::rec(0x0042BDE0, self, inObjects ? (uint32_t)(uintptr_t)dst : 0xFFFFFFFFu);
    const uint32_t v = lab::ret32();
    memcpy(dst, &v, 4);                                                        // exactly the 4 bytes the real read writes
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004ED490, 83, ZHM2CameraClass_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004ED490;
    lab::CallMocks cm;
    cm.mock(0x00435940, (void*)&M435940);                                        // __thiscall, 1 stack arg
    cm.mock(0x0042BDE0, (void*)&M42BDE0);                                        // __thiscall, 1 stack arg (the destination pointer)
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);         // __thiscall, 1 stack arg, full EAX
    cm.sites({0x004ED499, 0x004ED4AE, 0x004ED4BC, 0x004ED4D1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t stream[0x40];
    g_lo = self; g_hi = self + sizeof self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2CameraClass_vf006(self, nullptr, stream); });
    }
    g_lo = g_hi = nullptr;
}
