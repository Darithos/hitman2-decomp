// Differential test: ZCar_ctor (0x0058FA70) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h). Direct calls mocked (callmock.h):
//  * 0x00595090 (base constructor, thiscall, 3 stack args): logs its arguments and fills the WHOLE object (0x1040 bytes) with a non-zero byte, so a dropped field store shows in the post-state;
//  * 0x00593680 (sub-object initialiser at this+0x32E, no args): logs `this` and writes 0x40 bytes there;
//  * 0x004206E0 (RegisterZMsg, thiscall on [sys+0x98], 4 stack args = 2 global ADDRESSES, 0, 0x2B): logs receiver + arguments and returns a random EAX (only AX is stored by the original:
//    the upper 16 bits are junk the word store must drop, the low 16 land at this+0x1035).
// EAX = this (full 32 bits compared). The guarded `[this+0x1031] = 0` of the original compares this+0x1031 with a stack address (never equal) -> unconditional store in the reimplementation.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZCar_ctor.cpp"

namespace {
uint32_t __fastcall M595090(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00595090, self, a1, a2, a3);
    memset(self, static_cast<int>((lab::ret32() & 0x7F) | 0x80), 0x1040);
    lab::put32(self, 0x1031, lab::ret32());
    lab::put32(self, 0x1035, lab::ret32());
    lab::put32(self, 0x1037, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M593680(void* self, void*) {
    lab::rec(0x00593680, self);
    memset(self, static_cast<int>((lab::ret32() & 0x7F) | 0x80), 0x40);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0058FA70, 324, ZCar_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0058FA70;
    lab::CallMocks cm;
    cm.mock(0x00595090, (void*)&M595090);
    cm.mock(0x00593680, (void*)&M593680);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0058FAA0, 0x0058FAB1, 0x0058FB88});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x1040];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZCar_ctor(self, nullptr, a1, a2, a3); });
    }
}
