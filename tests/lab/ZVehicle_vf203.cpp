// Differential test: ZVehicle_vf203 (0x005967A0) against the original code. Global fixture: 0x006A8C64 (lab::SysIf, read twice). 0x00424330 is mocked: the first call's result is ignored
// by the function, the second returns 0 or one of two mock objects. The objects' vf196 (NO stack argument; its FULL EAX is compared with 7) and this->vf72 (3 stack args, RET 0xC) are naked EAX
// pass-throughs that sometimes return their entry EAX unchanged / write only AL / return exactly 7, so the full EAX proves the preloads (vf196: EAX = obj; vf72: EAX = the vtable pointer of this).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZVehicle_vf203.cpp"

namespace {
void* g_obj[2] = {nullptr, nullptr};
uint32_t Out(uint32_t eaxIn, uint32_t special) {
    switch (lab::ret32() % 8) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return lab::ret32();
        case 4: return 0u;
        case 5: return (eaxIn & 0xFFFFFF00u) | 7u;                                       // AL = 7 but the rest of EAX is not: != 7
        default: return special;
    }
}
uint32_t __cdecl HV0(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id) {
    lab::rec(id, ecxv);
    return Out(eaxIn, 7u);
}
uint32_t __cdecl HV3(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(id, ecxv, a, b, d);
    return Out(eaxIn, 0u);
}
__declspec(naked) void M196() { __asm { push 196
                                       push edx
                                       push eax
                                       push ecx
                                       call HV0
                                       add  esp, 16
                                       ret } }
__declspec(naked) void M72() { __asm { push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push 72
                                      push edx
                                      push eax
                                      push ecx
                                      call HV3
                                      add  esp, 28
                                      ret  12 } }
uint32_t __fastcall M424330(void* self, void*, uint32_t a) {
    const bool first = lab::g_env.log.empty();
    lab::rec(0x00424330, self, a);
    const uint32_t r = lab::ret32();
    if (first) return r;                                                                // ignored by the function
    switch (r % 3) {
        case 0: return 0u;
        default: return (uint32_t)(uintptr_t)g_obj[(r >> 8) & 1];
    }
}
} // namespace

LAB_TEST(0x005967A0, 96, ZVehicle_vf203) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005967A0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x005967B8, 0x005967CC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t arg[0x40];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t objB[0x80];
    g_obj[0] = objA;
    g_obj[1] = objB;
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(72, (void*)&M72);
    vtObj.set(196, (void*)&M196);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZVehicle_vf203(self, nullptr, arg); });
    }
}
