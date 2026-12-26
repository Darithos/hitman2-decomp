// Differential test: FUN_005ef780 (0x005EF780, __thiscall(this), plain RET): `h = 0x005F93B0(this+0x3E); return [0x00664450](g_pSysInterface->[0x98], h)`.
//  * 0x005F93B0 (__thiscall, no stack argument, plain RET) is mocked at its call site 0x005EF783 (MockU32: logs ECX = this + 0x3E, returns a random full EAX).
//  * g_pSysInterface (0x006A8C64, reached through the .rdata cell 0x006643D8) is the ready-made fixture lab::SysIf; the engine object at sys+0x98 is the receiver ECX of the pointer call.
//  * The .rdata function pointer 0x00664450 (real value 0x004242C0 = SRefToPtr, __thiscall, ONE stack argument, RET 4) is patched with a NAKED pass-through mock (the way the IAT is patched in
//    tests/lab/FUN_0041ba80.cpp; restored afterwards): it logs ECX, the EAX it is entered with (the original holds the cell value 0x006A8C64 in EAX there) and its argument, and returns its
//    entry EAX unchanged / with only AL replaced / random. The full EAX is compared, so a missing EAX preload shows.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005ef780.cpp"

namespace {
struct RdataPatch {
    uintptr_t slot; uint32_t old;
    RdataPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~RdataPatch() { memcpy((void*)slot, &old, 4); }
};
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x00664450, self, eaxIn, a);
    return Leak(eaxIn);
}
__declspec(naked) void MPtr() {                 // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005EF780, 29, FUN_005ef780) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EF780;
    RdataPatch patch(0x00664450, (void*)&MPtr);
    lab::CallMocks cm;
    cm.mock(0x005F93B0, (void*)&lab::MockU32<0x005F93B0>::fn);
    cm.sites({0x005EF783});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ef780(self, nullptr); });
    }
}
