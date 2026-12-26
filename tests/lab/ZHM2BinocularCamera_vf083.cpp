// Differential test: ZHM2BinocularCamera_vf083 (0x004EBE70) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h). Full EAX compared.
//   slot 136 / 155 on this: (this, &rect) RET 4 logging the 4-float rect BY VALUE (stack address) then scribbling over it / (this, id) RET 4
//   0x004EB980 (this, 1) RET 4;  0x00424330 GeomRefToPtr (ECX = sys+0x98, id) -> a mock object or null (the original then returns 0)
//   obj slot 9 (RET 0) -> o2, a second mock object (never null: the original uses it unchecked); 0x005C2BE0 (ECX = this+0x1D4)
//   o2 slot 41 (this+0x1D4) RET 4: a NAKED pass-through mock that sometimes returns its ENTRY EAX unchanged (in the original EAX = o2's vtable pointer), sometimes writes only AL, sometimes a full EAX
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2BinocularCamera_vf083.cpp"

namespace {
uint32_t __fastcall S136(void* self, void*, uint32_t* r) {
    lab::rec(136, self);
    for (int k = 0; k < 4; ++k) lab::g_env.log.push_back(r[k]);
    for (int k = 0; k < 4; ++k) r[k] = lab::ret32();
    return lab::ret32();
}
void* g_o2 = nullptr;
uint32_t __fastcall S9(void* self, void*) { lab::rec(9, self); return (uint32_t)(uintptr_t)g_o2; }
uint32_t __fastcall M5C2BE0(void* self, void*) { lab::rec(0x005C2BE0, self); return lab::ret32(); }
uint32_t __cdecl H41(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(41, ecxv, arg);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();
    }
}
__declspec(naked) void M41() {                                                 // __thiscall, 1 stack arg (RET 4): H41(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H41
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x004EBE70, 168, ZHM2BinocularCamera_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EBE70;
    lab::MockVT vtSelf, vtObj, vtO2;
    vtSelf.set(136, (void*)&S136);
    vtSelf.set(155, (void*)&lab::MockU32<155, uint32_t>::fn);
    vtObj.set(9, (void*)&S9);
    vtO2.set(41, (void*)&M41);
    lab::CallMocks cm;
    cm.mock(0x004EB980, (void*)&lab::MockU32<0x004EB980, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.sites({0x004EBECF, 0x004EBEE7, 0x004EBF02});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t o2[0x80];
    g_o2 = o2;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(o2, sizeof o2);
    sys.declare(sc);
    lab::g_retPtrs = {objA, nullptr};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, o2, sizeof o2);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(o2, 0, vtO2.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2BinocularCamera_vf083(self, nullptr); });
    }
}
