// Differential test: FUN_005efab0 (0x005EFAB0, __thiscall(this, a), RET 4): `r = [0x006643E4](g_pSysInterface->[0x98], a); if (r) { [this+0x48AF] = a; [this+0x4865] = [this+0x4861] =
// [this+0x485D] = 0 } return 0`.
//  * g_pSysInterface (reached through the .rdata cell 0x006643D8) is the ready-made fixture lab::SysIf.
//  * The .rdata function pointer 0x006643E4 (real value 0x00424330 = GeomRefToPtr, __thiscall, ONE stack argument, RET 4) is patched with a NAKED pass-through mock (restored afterwards): it logs
//    ECX, the EAX it is entered with (the original holds the cell value 0x006A8C64 in EAX there) and its argument, and returns its entry EAX unchanged (a non-zero value) / with only AL replaced /
//    zero / random. The full EAX is compared (always 0) and the four stored fields are compared in the post-state.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005efab0.cpp"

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
uint32_t __cdecl H(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x006643E4, self, eaxIn, a);
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0;
        case 3: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void MPtr() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        call H
                                        add  esp, 12
                                        ret  4 } }
} // namespace

LAB_TEST(0x005EFAB0, 63, FUN_005efab0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EFAB0;
    RdataPatch patch(0x006643E4, (void*)&MPtr);
    alignas(16) uint8_t self[0x4A10];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005efab0(self, nullptr, a); });
    }
}
