// Differential test: ZWINDOWS_vf196 (0x004BDBE0) against the original code. Global fixture: 0x006A8C64 (lab::SysIf). 0x00424310 is mocked (random full EAX = the reference passed on).
// The sub-object at this+0x1A0 has a mock vtable: slot 11 (RET 4; the FULL EAX is tested for zero) and slot 32 (3 stack args: the reference, the float -(int)obj->0x48 as 4 raw bytes, 0; RET 0xC)
// are naked EAX pass-throughs that sometimes return their entry EAX unchanged / only AL / zero. Slot 11 sometimes swaps the vtable pointer of the sub-object for a second table whose
// slot 32 has another log id: the original reads that pointer again before the second call. The int field takes boundary values (0, +-1, INT_MIN, values beyond 2^24 that round).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf196.cpp"

namespace {
void* g_alt = nullptr;
uint32_t Out(uint32_t eaxIn) {
    switch (lab::ret32() % 6) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;                                              // only AL = 0 written: the full EAX stays non-zero when the upper bits are
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return 0u;
        case 4: return lab::ret32();
        default: return 0u;
    }
}
uint32_t __cdecl HV1(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a) {
    lab::rec(id, ecxv, a);
    if (lab::ret32() % 3 == 0) lab::putp(ecxv, 0, g_alt);
    return Out(eaxIn);
}
uint32_t __cdecl HV3(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(id, ecxv, a, b, d);
    return Out(eaxIn);
}
__declspec(naked) void M11() { __asm { push dword ptr [esp + 4]
                                      push 11
                                      push edx
                                      push eax
                                      push ecx
                                      call HV1
                                      add  esp, 20
                                      ret  4 } }
__declspec(naked) void M32() { __asm { push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push 32
                                      push edx
                                      push eax
                                      push ecx
                                      call HV3
                                      add  esp, 28
                                      ret  12 } }
__declspec(naked) void M32b() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push 232
                                       push edx
                                       push eax
                                       push ecx
                                       call HV3
                                       add  esp, 28
                                       ret  12 } }
} // namespace

LAB_TEST(0x004BDBE0, 86, ZWINDOWS_vf196) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BDBE0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x004BDBF5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t obj[0x80];
    lab::MockVT vtA, vtB;
    vtA.set(11, (void*)&M11);
    vtA.set(32, (void*)&M32);
    vtB.set(11, (void*)&M11);
    vtB.set(32, (void*)&M32b);
    g_alt = vtB.slot;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    static const uint32_t kField[] = {0u, 1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x01000001u, 0x00FFFFFFu, 0xFEFFFFFFu, 0x80000001u, 123456789u};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(self, 0x1A0, vtA.slot);
        if (c.rng.below(4) != 0) lab::put32(obj, 0x48, kField[c.rng.below(sizeof kField / sizeof kField[0])]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZWINDOWS_vf196(self, nullptr, obj); });
    }
}
