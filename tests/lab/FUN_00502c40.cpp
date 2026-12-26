// Differential test: FUN_00502c40 (0x00502C40, thiscall, no stack argument, plain RET) against the original code. 0x00506310 (thiscall, no stack argument) and 0x00422260 (GetGlobalCom:
// plain RET, returns a pointer; the mock hands out the mock com object or null... never null here, the original dereferences it) are mocked; the com object's slot 8 (CSharedCom::SetVal,
// two stack arguments, RET 8) is a NAKED pass-through mock entered with EAX = the object, logging both arguments (the addresses of the two .data strings) and returning its entry EAX / a
// modified AL / a random EAX. g_pSysInterface (0x006A8C64) is a Scene pointer global whose +0x98 field is passed to 0x00422260. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00502c40.cpp"

namespace {
uint32_t Partial(uint32_t eaxIn) {
    const uint32_t x = lab::ret32();
    switch (x & 3u) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H8(uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2) {
    lab::rec(8, self, a1, a2, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void M8() {                                                 // __thiscall, two stack arguments (RET 8)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H8
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00502C40, 39, FUN_00502c40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00502C40;
    lab::CallMocks cm;
    cm.mock(0x00506310, (void*)&lab::MockU32<0x00506310>::fn);
    cm.mock(0x00422260, (void*)&lab::MockPtr<0x00422260>::fn);
    cm.sites({0x00502C40, 0x00502C50});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(8, (void*)&M8);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t com[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sys.declare(sc);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(com);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        lab::putp(com, 0, vt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00502c40(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
