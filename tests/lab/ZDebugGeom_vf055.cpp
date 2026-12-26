// Differential test: ZDebugGeom_vf055 (0x00439F00) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x7C4 is the float that is compared with 0.0 with
// FCOMP; EQUAL returns EAX = (sys & 0xFFFF0000) | x87 status word, so the lab clears the x87 flags before both runs, like tests/lab/ZPlayer_vf338.cpp). Direct call 0x005C2BE0 (writes the
// 36-byte matrix) is mocked; a2's slot 38 logs the matrix and the 12-byte vector by value; a1's slot 129 (the LAST call, result = EAX) is a naked mock that logs (entry EAX - &matrix)
// and the 5 arguments (matrix and vector by value) and returns that delta plus a scripted value / only AL: the original's EAX at the call is the ADDRESS of its stack frame, which
// differs between the runs, so the delta (must be 0: the reimplementation preloads EAX = &matrix) stands in for it.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZDebugGeom_vf055.cpp"

namespace {
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }
void __fastcall M5C2BE0(uint32_t* m, void*) {                      // __thiscall, no args: ECX = the 36-byte matrix (not logged: a stack address); writes all 36 bytes
    lab::rec(0x005C2BE0, nullptr);
    for (int i = 0; i < 9; ++i) m[i] = lab::ret32();
}
uint32_t __fastcall M38(void* self, void*, const uint32_t* m, const uint32_t* v) {      // __thiscall, 2 stack args
    lab::rec(38, self);
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(m[i]);
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(v[i]);
    return lab::ret32();
}
uint32_t __cdecl H129(void* ecxv, uint32_t eaxIn, const uint32_t* m, const uint32_t* v, uint32_t x, uint32_t y, uint32_t z) {
    lab::rec(129, ecxv, x, y, z);
    lab::g_env.log.push_back(eaxIn - (uint32_t)(uintptr_t)m);         // 0 when the caller preloaded EAX = &matrix
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(m[i]);
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(v[i]);
    const uint32_t delta = eaxIn - (uint32_t)(uintptr_t)m;
    const uint32_t r = lab::ret32();
    if (r & 1) return delta + lab::ret32();                           // "returns without writing EAX"
    if (r & 2) return (delta & 0xFFFFFF00u) | (lab::ret32() & 0xFF);  // writes only AL
    return lab::ret32();
}
__declspec(naked) void M129() {                                      // __thiscall(ecx, 5 stack args), RET 20: H129(ecx, eax, m, v, x, y, z)
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        call H129
        add  esp, 28
        ret  20
    }
}
}

LAB_TEST(0x00439F00, 134, ZDebugGeom_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00439F00;
    lab::CallMocks cm;
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.sites({0x00439F2A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA1, vtA2;
    vtA1.set(129, (void*)&M129);
    vtA2.set(38, (void*)&M38);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t a1[0x40];
    alignas(16) uint8_t a2[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(a2, sizeof a2);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, a2, sizeof a2);
        lab::putp(a1, 0, vtA1.slot);
        lab::putp(a2, 0, vtA2.slot);
        sys.fill(c.rng);
        switch (c.rng.below(5)) {                                    // the compared float: +0, -0, special (NaN, inf, ...), random
            case 0: lab::put32(sys.blk, 0x7C4, 0u); break;
            case 1: lab::put32(sys.blk, 0x7C4, 0x80000000u); break;
            case 2: lab::put32(sys.blk, 0x7C4, lab::specialF32(c.rng)); break;
            default: break;
        }
        const uint32_t a3 = c.rng.coin() ? 0u : c.rng.u32() | 1u;
        const uint32_t a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self, a1, a2, a3, a4); }, [&] { clearX87Flags(); return h2::impl::ZDebugGeom_vf055(self, nullptr, a1, a2, a3, a4); });
    }
}
