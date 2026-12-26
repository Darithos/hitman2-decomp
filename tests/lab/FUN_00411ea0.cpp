// Differential test: FUN_00411ea0 (0x00411EA0) against the original code.
//  * 0x00410350 (__thiscall, no stack argument, plain RET) is a NAKED mock (the call site 0x00411EA3 is rewritten) that logs ECX and its entry EAX and, like the real function, sometimes
//    returns WITHOUT writing EAX / only AL / all of EAX;
//  * the import CP5DLL::P5_SetMouseState is called through the IAT slot 0x0063B1E4: the test PATCHES that dword (VirtualProtect, restored at the end) to a NAKED mock
//    (__thiscall, two stack arguments, RET 8) that logs the entry EAX, ECX and both arguments and returns partial/full EAX values, so the real import code never runs;
//  * global fixture g_pSysInterface (0x006A8C64, lab::SysIf); the branch bytes (this+0x3C, sys+0x61, this+0x45) are driven to zero and non-zero explicitly.
// The original is entered through lab::EaxThunk with a random EAX; the full EAX, the store at this+0x46 and the call log are compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/FUN_00411ea0.cpp"

namespace {
uint32_t Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H350(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00410350, ecxv, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void M350() { __asm { push eax
                                        push ecx
                                        call H350
                                        add  esp, 8
                                        ret } }
uint32_t __cdecl HP5(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b) {
    lab::rec(0x0063B1E4, ecxv, a, b, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void MP5() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push ecx
                                       push eax
                                       call HP5
                                       add  esp, 16
                                       ret  8 } }
struct IatPatch {                                    // the IAT slot lives in a read-only page of the mapped image
    uint32_t* slot; uint32_t old; DWORD prot;
    IatPatch(uint32_t addr, void* fn) : slot(reinterpret_cast<uint32_t*>(addr)), old(*slot), prot(0) {
        VirtualProtect(slot, 4, PAGE_READWRITE, &prot);
        *slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(fn));
    }
    ~IatPatch() { DWORD p; *slot = old; VirtualProtect(slot, 4, prot, &p); }
};
} // namespace

LAB_TEST(0x00411EA0, 56, FUN_00411ea0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00411EA0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00410350, (void*)&M350);
    cm.sites({0x00411EA3});
    if (!cm.ok()) c.fail("call mock setup failed");
    IatPatch iat(0x0063B1E4, (void*)&MP5);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(4) == 0) self[0x3C] = 0;
        if (c.rng.below(4) == 0) lab::put32(sys.blk, 0x60, lab::get32(sys.blk, 0x60) & 0xFFFF00FFu);   // sys[0x61] = 0
        if (c.rng.below(4) == 0) self[0x45] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00411ea0(self, k); });
    }
}
