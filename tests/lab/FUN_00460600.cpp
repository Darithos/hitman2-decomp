// Differential test: FUN_00460600 (0x00460600, __thiscall, no stack argument, plain RET, x87) against the original code.
//  * __ftol 0x005A145C (site 0x00460619): NAKED mock, pops ST0 as a double, logs its exact bits (the FLD/FMUL chain at the live precision), returns a scripted EAX k. In a few cases it also rewrites
//    [g_pSysInterface+0x38] or switches the global pointer to another block (both are RE-READ by the original after the call, so a hoisted read in the reimplementation shows up).
//  * this.vf22 (call [vtable+0x58], one stack argument 0x10, RET 4; EAX AT THE CALL = the vtable pointer) is a NAKED pass-through mock that logs ECX, the argument and its entry EAX and returns it
//    unchanged / with only AL replaced / random. The full EAX is compared.
//  * global 0x006A8C64 (g_pSysInterface, a pointer, lab::SysIf fixture).
// The path where this+0x7C equals the address of the function's own `push ecx` slot (a stack address) is not driven: it needs `this` to lie on the stack.
// Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00460600.cpp"

namespace {
uint8_t* g_sysBlk = nullptr;
uint8_t* g_alt = nullptr;
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145Cu, nullptr, lo, hi);
    const uint32_t r = lab::ret32();
    const uint32_t m = lab::ret32() % 5;
    if (m == 0 && g_sysBlk) lab::put32(g_sysBlk, 0x38, lab::ret32());
    if (m == 1 && g_alt) lab::putp((void*)(uintptr_t)0x006A8C64, 0, g_alt);
    return r;
}
__declspec(naked) void Mftol() {
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
uint32_t __cdecl H22(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(22, self, a);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M22() { __asm push dword ptr [esp + 4] __asm push eax __asm push ecx __asm call H22 __asm add esp, 12 __asm ret 4 }
} // namespace

LAB_TEST(0x00460600, 56, FUN_00460600) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00460600;
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x00460619});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(22, (void*)&M22);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t alt[0x2000];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alt, sizeof alt);
    sys.declare(sc);
    g_sysBlk = sys.blk;
    g_alt = alt;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alt, sizeof alt);
        sys.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                 // the mock may have switched the global to `alt` in the previous case
        lab::putp(self, 0, vt.slot);
        uint32_t fb;
        if (i % 4 == 0) fb = lab::specialF32q(c.rng);
        else { const float f = c.rng.f(-5000.0f, 5000.0f); memcpy(&fb, &f, 4); }
        lab::put32(self, 0x72, fb);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00460600(self, nullptr); });
    }
    g_sysBlk = nullptr;
    g_alt = nullptr;
}
