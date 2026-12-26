// Differential test: ZHitmanActionPoison_HidePoison (0x00522590, plain RET) against the original code. Three objects: the action (this), the hitman at this+8 (mock vtable, slot 317 =
// call [vt+0x4F4], one stack argument) and the geometry object that the (mocked) direct call 0x00424330 returns (mock vtable, slot 171 = call [vt+0x2AC], two stack arguments, a NAKED
// pass-through mock that logs its entry EAX and returns it unchanged / with only AL written / fully: the original returns that EAX, so a missing preload shows up in the log and in the full
// EAX compare). g_pSysInterface (0x006A8C64, SysIf fixture): +0x98 is the engine object that 0x00424330 receives as ECX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHitmanActionPoison_HidePoison.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H171(uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2) {
    lab::rec(171, self, a1, a2, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M171() {                 // __thiscall, two stack arguments (RET 8)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H171
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00522590, 53, ZHitmanActionPoison_HidePoison) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00522590;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);   // __thiscall, 1 stack arg (RET 4), returns a pointer
    cm.sites({0x005225B0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t hitman[0x40];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT hvt, gvt;
    hvt.set(317, (void*)&lab::MockU32<317, uint32_t>::fn);
    gvt.set(171, (void*)&M171);
    lab::g_retPtrs.assign(1, geom);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hitman, sizeof hitman);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hitman, sizeof hitman);
        lab::fill(c.rng, geom, sizeof geom);
        sys.fill(c.rng);
        lab::putp(hitman, 0, hvt.slot);
        lab::putp(geom, 0, gvt.slot);
        lab::putp(self, 0x08, hitman);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionPoison_HidePoison(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
