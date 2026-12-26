// Differential test: ZCAMERA_ctor (0x0042FED0) against the original code. Direct callees mocked (tests/lab/callmock.h):
//   0x0043BAF0  __thiscall(this, a1, a2, a3), RET 12: logs its arguments; writes random dwords into the object (fields the constructor later overwrites)
//   0x0042FD50  __thiscall(ecx = this+0x74), no stack args: logs ECX
//   0x00430BA0  __thiscall(this, rect*), RET 4: logs `this` and the VALUES of the 16-byte rectangle (the pointer is a stack address of the callee's frame, never logged), then writes the
//               whole 16-byte local region with random dwords (the original's local has exactly that room) and rewrites this+0x44 with a random dword (the constructor must RE-READ it)
// g_pSysInterface (0x006A8C64) is a pointer global: lab::SysIf fixture (sysif.h); the engine object at [sys+0x98] holds a random dword at +0xAD8. EAX compared in full (= this).
// The two overlapping unaligned stores (+0x181 / +0x185 / +0x189 / +0x18A / +0x18E) are compared byte by byte in the post-state. The MSVC 6 exception frame (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCAMERA_ctor.cpp"

namespace {
uint32_t __fastcall M43BAF0(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x0043BAF0, self, a1, a2, a3);
    lab::put32(self, 0x18, lab::ret32());
    lab::put32(self, 0x44, lab::ret32());
    lab::put32(self, 0x74, lab::ret32());
    lab::put32(self, 0x181, lab::ret32());
    lab::put32(self, 0x18E, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M430BA0(void* self, void*, uint32_t* rect) {
    lab::rec(0x00430BA0, self, rect[0], rect[1], rect[2], rect[3]);
    for (int i = 0; i < 4; ++i) rect[i] = lab::ret32();
    lab::put32(self, 0x44, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042FED0, 269, ZCAMERA_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042FED0;
    lab::CallMocks cm;
    cm.mock(0x0043BAF0, (void*)&M43BAF0);
    cm.mock(0x0042FD50, (void*)&lab::MockU32<0x0042FD50>::fn);
    cm.mock(0x00430BA0, (void*)&M430BA0);
    cm.sites({0x0042FF01, 0x0042FF0F, 0x0042FFBA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x1C0];                      // object is 0x192 bytes; the tail and a second object are guards (EAX must follow ECX)
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        sys.fill(c.rng);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZCAMERA_ctor(self, nullptr, a1, a2, a3); });
    }
}
