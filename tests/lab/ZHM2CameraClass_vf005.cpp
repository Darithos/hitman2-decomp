// Differential test: ZHM2CameraClass_vf005 (0x004ED440) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf). Direct calls mocked: 0x00435730 (the base save: only AL
// is tested, the early path returns its full EAX; AL = 0 about a third of the time, upper bits random), 0x00424310 (full EAX), and 0x0042BDC0 twice (the stream write: its result of the SECOND call
// carries the upper 24 bits of the final EAX, `mov al,1` replaces the low byte). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2CameraClass_vf005.cpp"

namespace {
uint32_t __fastcall M435730(void* self, void*, void* stream) {
    lab::rec(0x00435730, self, stream);
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return r & 0xFFFFFF00u;                                    // AL = 0: the function returns this EAX
    return (r & 0xFFFFFF00u) | (1u + (r >> 8) % 255u);                         // AL non-zero (any value), upper bits random
}
} // namespace

LAB_TEST(0x004ED440, 76, ZHM2CameraClass_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004ED440;
    lab::CallMocks cm;
    cm.mock(0x00435730, (void*)&M435730);                                        // __thiscall, 1 stack arg
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);         // __thiscall, 1 stack arg, full EAX
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);         // __thiscall, 1 stack arg, full EAX (real: mov eax,esi)
    cm.sites({0x004ED449, 0x004ED46A, 0x004ED472, 0x004ED480});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t stream[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2CameraClass_vf005(self, nullptr, stream); });
    }
}
