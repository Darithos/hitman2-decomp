// Differential test: ZItemWeapon_vf213_BeginReload (0x00477020) against the original code (plain RET; EAX = 0, the vf257 result or the last vf70 result).
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): only +0x98 (engine block, ECX of 0x00424330) is used.
// Mocks (NAKED pass-throughs wherever the original's EAX at the call matters; each logs its entry EAX and sometimes returns it unchanged):
//  * 0x004746C0 (__thiscall, 2 args, RET 8): result ignored. 0x00424330 (1 arg): a pointer from {null, blkA, blkB}; blkA/blkB carry a vtable (slot 70 = 0x118, THREE stack args, RET 12; slot 12 = 0x30)
//    and +8 -> a flags block (+0x3C random: bit 10 drives vf12).
//  * this slot 180 (0x2D0, no stack arg): logs its entry EAX (= the EAX the first block left: 0 or the last vf70 result); returns 0, the object `dd`, or its entry EAX only when that is 0 (the
//    original dereferences the result unchecked, a small non-zero EAX would crash both).
//  * dd slot 115 (0x1CC, 1 stack arg: 0x200074): logs entry EAX (= dd's vtable pointer), returns a scripted EAX (AL zero or not); dd slot 257 (0x404, no stack arg): logs entry EAX (= the vf115
//    result), returns 0, a scripted value or its entry EAX unchanged.
// Paths: both 0x00424330 calls null / non-null, vf180 null / non-null, AL zero / non-zero, vf257 zero / non-zero (early return), bit 10 set / clear.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemWeapon_vf213_BeginReload.cpp"

namespace {
void* s_dd = nullptr;

uint32_t __cdecl H70(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(70, self, eaxIn, a1, a2, a3);
    const uint32_t r = lab::ret32();
    return (r % 2 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void M70() {              // __thiscall, three stack args, RET 12; EAX passes through
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H70
        add  esp, 20
        ret  12
    }
}
uint32_t __cdecl H180(void* self, uint32_t eaxIn) {
    lab::rec(180, self, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn == 0 ? eaxIn : 0u;
        case 1: return 0u;
        default: return (uint32_t)(uintptr_t)s_dd;
    }
}
__declspec(naked) void M180() {             // __thiscall, no stack args, plain RET; EAX passes through
    __asm {
        push eax
        push ecx
        call H180
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H115(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(115, self, eaxIn, a1);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return r & 0xFFFFFF00u;                 // AL = 0, upper bits junk
        case 1: return r | 1u;
        default: return eaxIn;                          // AL = low byte of dd's vtable pointer (random)
    }
}
__declspec(naked) void M115() {             // __thiscall, one stack arg, RET 4; EAX passes through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H115
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H257(void* self, uint32_t eaxIn) {
    lab::rec(257, self, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return 0u;
        case 1: return eaxIn;
        default: return lab::ret32();
    }
}
__declspec(naked) void M257() {             // __thiscall, no stack args, plain RET; EAX passes through
    __asm {
        push eax
        push ecx
        call H257
        add  esp, 8
        ret
    }
}
}

LAB_TEST(0x00477020, 289, ZItemWeapon_vf213_BeginReload) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00477020;
    lab::CallMocks cm;
    cm.mock(0x004746C0, (void*)&lab::MockU32<0x004746C0, uint32_t, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x00477028, 0x00477040, 0x004770D6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t blkA[0x40], blkB[0x40], flgA[0x80], flgB[0x80], dd[0x40];
    lab::MockVT svt, evt, dvt;
    svt.set(180, (void*)&M180);
    evt.set(70, (void*)&M70);
    evt.set(12, (void*)&lab::MockU32<12>::fn);
    dvt.set(115, (void*)&M115);
    dvt.set(257, (void*)&M257);
    s_dd = dd;
    lab::g_retPtrs = {nullptr, blkA, blkB, blkA, blkB};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blkA, sizeof blkA); sc.add(blkB, sizeof blkB);
    sc.add(flgA, sizeof flgA); sc.add(flgB, sizeof flgB);
    sc.add(dd, sizeof dd);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blkA, sizeof blkA); lab::fill(c.rng, blkB, sizeof blkB);
        lab::fill(c.rng, flgA, sizeof flgA); lab::fill(c.rng, flgB, sizeof flgB);
        lab::fill(c.rng, dd, sizeof dd);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(blkA, 0, evt.slot); lab::putp(blkB, 0, evt.slot);
        lab::putp(blkA, 8, flgA); lab::putp(blkB, 8, flgB);
        lab::putp(dd, 0, dvt.slot);
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self); }, [&] { return h2::impl::ZItemWeapon_vf213_BeginReload(self, nullptr); });
    }
}
