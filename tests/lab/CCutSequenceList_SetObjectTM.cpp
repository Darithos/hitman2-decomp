// Differential test: CCutSequenceList_SetObjectTM (0x004916F0, __thiscall, RET 0xC) against the original code. Global fixture g_pSysInterface (+0x98 = the engine object, ECX of the mocked
// 0x00424320: 1 stack arg, returns the block `s` or 0). 0x00490AC0 is mocked __stdcall (1 stack arg = [s+0x54], RET 4, it never reads ECX; returns the object block `o` (own vtable) or 0).
// The virtual slot 211 of `o` (2 stack args) and 0x005BC970 (ECX = s, 2 stack args, RET 8) are NAKED pass-throughs (entry EAX returned sometimes / only AL replaced / zero / random; the entry
// EAX is logged, so a missing preload fails). EAX compared in full on all four paths (s null, o found, o not found).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CCutSequenceList_SetObjectTM.cpp"

namespace {
uint8_t* sot_o = nullptr;
uint32_t __cdecl sot_H(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(slot, self, a, b, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void sot_M211() { __asm { push dword ptr [esp + 8]
                                           push dword ptr [esp + 8]
                                           push ecx
                                           push eax
                                           push 211
                                           call sot_H
                                           add  esp, 20
                                           ret  8 } }
__declspec(naked) void sot_M5BC970() { __asm { push dword ptr [esp + 8]
                                              push dword ptr [esp + 8]
                                              push ecx
                                              push eax
                                              push 0x005BC970
                                              call sot_H
                                              add  esp, 20
                                              ret  8 } }
uint32_t __stdcall sot_M490AC0(uint32_t a) {
    lab::rec(0x00490AC0, nullptr, a);
    return (lab::ret32() % 3 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sot_o));
}
} // namespace

LAB_TEST(0x004916F0, 94, CCutSequenceList_SetObjectTM) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004916F0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t sblk[0x80];
    alignas(16) uint8_t oblk[0x40];
    sot_o = oblk;
    lab::MockVT vt;
    vt.set(211, (void*)&sot_M211);
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&lab::MockPtr<0x00424320, uint32_t>::fn);
    cm.mock(0x00490AC0, (void*)&sot_M490AC0);
    cm.mock(0x005BC970, (void*)&sot_M5BC970);
    cm.sites({0x00491705, 0x00491716, 0x00491744});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sblk, sizeof sblk);
    sc.add(oblk, sizeof oblk);
    sys.declare(sc);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(sblk);
    lab::g_retPtrs.push_back(nullptr);
    lab::g_retPtrs.push_back(sblk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sblk, sizeof sblk);
        lab::fill(c.rng, oblk, sizeof oblk);
        sys.fill(c.rng);
        lab::putp(oblk, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc); }, [&] { return h2::impl::CCutSequenceList_SetObjectTM(self, nullptr, a, b, cc); });
    }
}
