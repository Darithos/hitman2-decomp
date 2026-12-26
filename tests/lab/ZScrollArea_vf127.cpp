// Differential test: ZScrollArea_vf127 (0x004C1950) against the original code. Lab v2: the destructor body 0x004C1970 (__thiscall, no stack args, plain RET) and the free routine
// 0x0043EE40 (__cdecl, ONE stack argument = this, the caller pops it) are mocked; both log their arguments and return a random full EAX, which the original discards
// (`mov eax,esi`): the result must be exactly `this`, in all 32 bits. The flag argument is random in all 32 bits plus explicit values with bit 0 set/clear and junk above it
// (only the low byte is tested by the original). The call log shows the order (destructor body first) and whether the free call happened.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollArea_vf127.cpp"

namespace {
uint32_t __fastcall ZScrollArea_vf127_MockDtor(void* self, void*) {
    lab::rec(0x004C1970, self);
    return lab::ret32();
}
uint32_t __cdecl ZScrollArea_vf127_MockFree(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C1950, 30, ZScrollArea_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);   // RET 4; EAX = this
    const Fn original = (Fn)0x004C1950;
    lab::CallMocks cm;
    cm.mock(0x004C1970, (void*)&ZScrollArea_vf127_MockDtor);
    cm.mock(0x0043EE40, (void*)&ZScrollArea_vf127_MockFree);
    cm.sites({0x004C1953, 0x004C1960});                      // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags &= ~1u; break;           // bit 0 clear, junk elsewhere
            case 3: flags |= 1u; break;            // bit 0 set, junk elsewhere
            case 4: flags = 0xFFFFFF00u; break;    // low byte clear, upper bytes set
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZScrollArea_vf127(self, nullptr, flags); });
    }
}
