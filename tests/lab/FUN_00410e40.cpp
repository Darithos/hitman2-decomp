// Differential test: FUN_00410e40 (0x00410E40) against the original code. Global fixture: g_pSysInterface (0x006A8C64, lab::SysIf) whose slot 26 returns a mock object (MockPtr from
// g_retPtrs) and the object's slot 21 is a NAKED mock (thiscall, RET 8) that logs the entry EAX, ECX and both arguments and, like real callees, sometimes returns WITHOUT writing EAX /
// writes only AL / all of EAX. Full EAX = (r & 0xFFFFFF00) | (r != 0) compared. 0x006835B4 is passed as an address (never read).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00410e40.cpp"

namespace {
uint32_t __cdecl H21(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(21, self, a, b, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | ((x % 3 == 0) ? 0u : (x & 0xFFu)); }
        default: { const uint32_t x = lab::ret32(); return (x % 3 == 0) ? 0u : x; }
    }
}
__declspec(naked) void M21() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push ecx
                                       push eax
                                       call H21
                                       add  esp, 16
                                       ret  8 } }
} // namespace

LAB_TEST(0x00410E40, 31, FUN_00410e40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00410E40;
    lab::SysIf sys;
    sys.vt.set(26, (void*)&lab::MockPtr<26>::fn);
    lab::MockVT ovt;
    ovt.set(21, (void*)&M21);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, ovt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00410e40(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
