// Differential test: ZItemWeapon_vf182 (0x00476DA0) against the original code (RET 4; EAX = r, the result of 0x00476CF0). x87: a double from vf73 minus a .rdata constant, FILD * double, __ftol.
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): +0x98 (engine block: ECX of 0x004242C0) and the vtable of the system interface (slot 73 = 0x124, read through the SECOND read of the global).
// Mocks:
//  * 0x00476CF0 (__thiscall, 1 arg): 0 for a quarter of the calls. 0x004242C0 (RET 4): 0 or the record `st` (+0x58, +0x5C, +0x78 are written by the function; st carries a vtable too).
//  * this slot 203 (0x32C, no stack arg): NAKED, logs its entry EAX (= the 0x004242C0 result in the original) and sometimes returns it unchanged (then the "object" is `st`: it has a vtable).
//  * sys slot 73 (0x124, 2 stack args: name address, 0x9AA; RET 8): NAKED, logs entry EAX (= sys' vtable pointer) and the args, leaves a scripted DOUBLE in ST0 (random, zeros, NaN, infinity ...)
//    and returns sometimes its entry EAX. wobj / st slot 199 (0x31C, no stack arg): NAKED, logs its entry EAX (= whatever the vf73 mock returned) and sometimes returns it unchanged.
//  * 0x005A145C (__ftol): NAKED, pops ST0 as a double and logs it (proves the FILD / FMUL in the live precision), returns a scripted EAX.
// Run at FNLAB_PC=24, 53 and 64 (see the hand-back): the FSUB and FMUL round in the live precision.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemWeapon_vf182.cpp"

namespace {
void* s_st = nullptr;
void* s_wobj = nullptr;
double s_d73 = 0;

uint32_t __fastcall M476(void* self, void*, uint32_t a) {
    lab::rec(0x00476CF0, self, a);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (lab::ret32() | 1u);
}
uint32_t __fastcall M4242(void* self, void*, uint32_t a) {
    lab::rec(0x004242C0, self, a);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (uint32_t)(uintptr_t)s_st;
}
uint32_t __cdecl H203(void* self, uint32_t eaxIn) {
    lab::rec(203, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r % 2 == 0) ? eaxIn : (uint32_t)(uintptr_t)s_wobj;
}
__declspec(naked) void M203() {             // __thiscall, no stack args, plain RET; EAX passes through
    __asm {
        push eax
        push ecx
        call H203
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H73(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(73, self, eaxIn, a1, a2);
    static const uint64_t special[] = {0x0000000000000000ull, 0x8000000000000000ull, 0x3FF0000000000000ull, 0x7FF0000000000000ull, 0xFFF0000000000000ull, 0x7FF8000000000000ull,
                                       0x4059000000000000ull, 0x0000000000000001ull, 0x41DFFFFFFFC00000ull, 0xC1E0000000000000ull};
    const uint32_t r = lab::ret32();
    uint64_t bits;
    if ((r & 3) == 0) bits = special[(r >> 2) % (sizeof special / sizeof special[0])];
    else {
        const double v = (double)(int32_t)lab::ret32() / 1024.0 + (double)(lab::ret32() & 0xFFFF) / 65536.0;
        memcpy(&bits, &v, 8);
    }
    memcpy(&s_d73, &bits, 8);
    return (lab::ret32() % 2 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void M73() {              // __thiscall, two stack args, RET 8; double in ST0, EAX passes through
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H73
        add  esp, 16
        fld  qword ptr [s_d73]
        ret  8
    }
}
uint32_t __cdecl H199(void* self, uint32_t eaxIn) {
    lab::rec(199, self, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return r;
        default: return (uint32_t)(int32_t)(lab::ret32() % 2001) - 1000;
    }
}
__declspec(naked) void M199() {             // __thiscall, no stack args, plain RET; EAX passes through
    __asm {
        push eax
        push ecx
        call H199
        add  esp, 8
        ret
    }
}
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    return lab::ret32();
}
__declspec(naked) void Mftol() {            // pops ST0 as a double, calls Hftol(lo, hi), returns its EAX; plain RET like __ftol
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
}

LAB_TEST(0x00476DA0, 179, ZItemWeapon_vf182) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00476DA0;
    lab::CallMocks cm;
    cm.mock(0x00476CF0, (void*)&M476);
    cm.mock(0x004242C0, (void*)&M4242);
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x00476DAD, 0x00476DC9, 0x00476E19});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t st[0x100];
    alignas(16) uint8_t wobj[0x40];
    lab::MockVT svt, ovt;
    svt.set(203, (void*)&M203);
    ovt.set(199, (void*)&M199);
    s_st = st; s_wobj = wobj;
    lab::SysIf sys;
    sys.vt.set(73, (void*)&M73);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(st, sizeof st);
    sc.add(wobj, sizeof wobj);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, st, sizeof st);
        lab::fill(c.rng, wobj, sizeof wobj);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(st, 0, ovt.slot);
        lab::putp(wobj, 0, ovt.slot);
        if (c.rng.below(2) == 0) lab::put32(self, 0xA6, c.rng.u32() & ~0xFFu);            // byte 0xA6 == 0 (the others are random)
        const uint32_t arg = c.rng.u32();
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, arg); }, [&] { return h2::impl::ZItemWeapon_vf182(self, nullptr, arg); });
    }
}
