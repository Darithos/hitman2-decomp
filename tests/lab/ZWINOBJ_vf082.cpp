// Differential test: ZWINOBJ_vf082 (0x004B9850) against the original code. Lab v2 call mocks for the three direct calls, vtable mocks for slots 82 and 28,
// global fixtures: 0x006A8C64 (pointer to a mock sysinterface whose +0x170C points at a mock object) and 0x006ADC93 (a byte, written).
// The 0x0068AAB0 argument of 0x005B22E0 is an ADDRESS (logged by value of the pointer); the mock for 0x005B22E0 is a __fastcall(ecx, edx).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJ_vf082.cpp"

namespace {
uint32_t __fastcall M5B22E0(void* ecx, void* edx) {                // result decides the byte global (zero about half of the time)
    lab::rec(0x005B22E0, ecx, edx);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall M28(void* self, void*, uint32_t* m) {          // the 9-dword matrix the original builds in its frame: logged by value, then overwritten entirely
    lab::rec(28, self);
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(m[i]);
    for (int i = 0; i < 9; ++i) m[i] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004B9850, 150, ZWINOBJ_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B9850;
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(28, (void*)&M28);
    vtObj.set(82, (void*)&lab::MockU32<82>::fn);
    lab::CallMocks cm;
    cm.mock(0x005B22E0, (void*)&M5B22E0);
    cm.mock(0x00455290, (void*)&lab::MockU32<0x00455290>::fn);
    cm.mock(0x0047EC10, (void*)&lab::MockU32<0x0047EC10>::fn);
    cm.sites({0x004B9870, 0x004B9881, 0x004B98DC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t sysif[0x1800];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.globalPtr(0x006A8C64, sysif, sizeof sysif);
    sc.global(0x006ADC93, 1);                                      // the byte the function writes
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysif, sizeof sysif);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::putp(sysif, 0x170C, obj);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJ_vf082(self, nullptr); });
    }
}
