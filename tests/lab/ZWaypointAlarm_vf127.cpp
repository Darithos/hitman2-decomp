// Differential test: ZWaypointAlarm_vf127 (0x00510130) against the original code. Both direct calls are mocked: 0x00510150 (__thiscall, no stack arguments, plain RET) and
// 0x0043EE40 (__cdecl, 1 stack argument popped by the caller). The flag word is random (all 32 bits) plus every low-byte pattern around bit 0: only bit 0 may matter.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointAlarm_vf127.cpp"

namespace {
uint32_t __fastcall MockDtorBody(void* self, void*) {                                // 0x00510150: no stack argument, plain RET
    lab::rec(0x00510150, self);
    lab::put32(self, 0x04, lab::ret32());                                             // scribble so a skipped / reordered call shows in the post-state
    return lab::ret32();
}
uint32_t __cdecl MockFree(void* obj) {                                               // 0x0043EE40: __cdecl, the caller pops the argument
    lab::rec(0x0043EE40, nullptr, (uint32_t)(uintptr_t)obj);
    lab::put32(obj, 0x08, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00510130, 30, ZWaypointAlarm_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00510130;
    lab::CallMocks cm;
    cm.mock(0x00510150, (void*)&MockDtorBody);
    cm.mock(0x0043EE40, (void*)&MockFree);
    cm.sites({0x00510133, 0x00510140});                                              // `call 0x00510150`, `call 0x0043ee40` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        switch (i & 7) {                                                              // bit 0 clear / set, with the other bits of the byte and word both ways
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags &= ~1u; break;
            case 3: flags |= 1u; break;
            case 4: flags = 0xFFFFFFFEu; break;                                       // bit 0 clear, everything else set
            case 5: flags = 0x100u; break;                                            // only a bit outside the tested byte
            default: break;
        }
        uint32_t ro = 0, rm = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return ro = original(self, flags); },
                  [&] { return rm = (uint32_t)(uintptr_t)h2::impl::ZWaypointAlarm_vf127(self, nullptr, flags); });
        c.eq32(ro, (uint32_t)(uintptr_t)self, "original returns this");
        c.eq32(rm, (uint32_t)(uintptr_t)self, "mine returns this");
    }
}
