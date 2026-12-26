// Differential test: FUN_005bda30 (0x005BDA30, __cdecl ZBaseGeom::operator delete(p)): byte [p+0x59] == 0 -> mgr.vf6(p), else mgr.vf8(p), mgr = [[[0x006643D8]]+0x98]+4 (global fixture
// g_pSysInterface, sysif.h). Slots 6 (+0x18) and 8 (+0x20) of the manager are NAKED RET 4 pass-through mocks: they log their slot, ECX, EDX (the vtable pointer), the stack argument and the EAX they
// are entered with (= p), and return that entry EAX unchanged half of the time, else a random full EAX. The original is called as a __cdecl (the caller pops its argument).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005bda30.cpp"

namespace {
uint32_t __cdecl H6(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    lab::rec(6, ecxv, eaxIn, edxv, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
uint32_t __cdecl H8(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    lab::rec(8, ecxv, eaxIn, edxv, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M6() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H6
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M8() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H8
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005BDA30, 39, FUN_005bda30) {
    typedef uint32_t(__cdecl * Fn)(void*);
    const Fn original = (Fn)0x005BDA30;
    lab::MockVT mvt;
    mvt.set(6, (void*)&M6);
    mvt.set(8, (void*)&M8);
    alignas(16) uint8_t obj[0x80];
    alignas(16) uint8_t mgr[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(sys.engine, 4, mgr);
        if (c.rng.below(3) == 0) obj[0x59] = 0;
        else if (c.rng.below(4) == 0) obj[0x59] = 1;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj); }, [&] { return h2::impl::FUN_005bda30(obj); });
    }
}
