// Differential test: FUN_005bb120 (0x005BB120): p == 0 -> word[this+0x5C] = 0, EAX = 0; else r = mgr.vf22(p) (mgr = [[[0x006643D8]]+0x98]+4, global fixture g_pSysInterface, sysif.h),
// word[this+0x5C] = low word of r, EAX = r. Slot 22 (+0x58) of the manager is a NAKED RET 4 pass-through mock: it logs ECX, EDX (the vtable pointer), the stack argument and the EAX it is entered with
// (= p), and returns that entry EAX unchanged half of the time (a callee that writes no EAX), else a random full EAX. p is null about a quarter of the time.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005bb120.cpp"

namespace {
uint32_t __cdecl H22(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    lab::rec(22, ecxv, eaxIn, edxv, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M22() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H22
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005BB120, 52, FUN_005bb120) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005BB120;
    lab::MockVT mvt;
    mvt.set(22, (void*)&M22);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t mgr[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(sys.engine, 4, mgr);
        void* p = (void*)(uintptr_t)c.rng.u32();
        if (c.rng.below(4) == 0) p = nullptr;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_005bb120(self, nullptr, p); });
    }
}
