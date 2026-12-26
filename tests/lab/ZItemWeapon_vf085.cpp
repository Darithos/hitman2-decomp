// Differential test: ZItemWeapon_vf085 (0x00477BF0): x87 (float result of a virtual call * 1024.0f -> __ftol), 10 virtual calls, a global pointer, 8 different EAX at the rets, entry EAX, a tail jump.
//   * the original is entered through lab::EaxThunk with a random EAX; ours gets the same value as entryEax; the full EAX is compared (R1);
//   * `this` has a mock vtable: slot 203 -> one of two template objects, 210 / 219 (RET 0, logged), 180 -> the owner object or NULL (~1/4);
//     the template's slot 198 is a NAKED mock returning a random float in ST0 and LOGGING its entry EAX (the original enters it with EAX = the template pointer);
//     the owner's slot 115 (RET 4, arg 0x80200014) and slot 353 (RET 0) are NAKED pass-throughs returning their ENTRY EAX unchanged / with AL cleared / junk: the original's EAX is the owner's vtable
//     pointer at the first and the slot-115 result at the tail jump, so a missing or wrong preload is a MISMATCH;
//   * 0x005A145C (__ftol, site 0x00477C36, plain `call` with ST0 as the argument and EAX as the result) is a NAKED mock that pops ST0 (so a missing / extra FPU push shows), logs its two dwords
//     and returns a random EAX; it ALSO zeroes this->0x9E in 1 of 4 runs: the original re-reads that field after the calls (drives the `jz 0x00477CE0` path, otherwise unreachable);
//   * g_pSysInterface (0x006A8C64) is a hand-made 0x100-byte block (only +0x38 is read; clock values small so that `this+0xA2 + ftol > sys+0x38` goes both ways); in 1 of 8 runs it
//     points INTO `this` so that this+0xA2 == sys+0x38 (the alias path of `cmp edi,eax`);
//   * run at FNLAB_PC=24 / 53 / 64.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/weapons/ZItemWeapon_vf085.cpp"

namespace {
void* g_self = nullptr;
bool g_clear9e = false;

uint32_t __cdecl FtolLog(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145Cu, nullptr, lo, hi);
    if (g_clear9e && (lab::ret32() & 3) == 0) lab::put32(g_self, 0x9E, 0);
    return lab::ret32();
}
__declspec(naked) void MFtol() {          // __ftol: ST0 in, EAX out; pops ST0
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        call FtolLog
        add  esp, 8
        ret
    }
}
float __cdecl H198(void* self, uint32_t eaxIn) {
    lab::rec(198u, self, eaxIn);
    return lab::retF();
}
__declspec(naked) void M198() {           // __thiscall, RET 0, float in ST0
    __asm {
        push eax
        push ecx
        call H198
        add  esp, 8
        ret
    }
}
void* g_owner = nullptr;
void* __fastcall S180(void* self, void*) {
    lab::rec(180u, self);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? nullptr : g_owner;
}
uint32_t pass(uint32_t eaxIn, uint32_t r) {
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + ((r >> 8) % 255u));
        default: return lab::ret32();
    }
}
uint32_t __cdecl H115(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(115u, self, a1);
    return pass(eaxIn, lab::ret32());
}
__declspec(naked) void M115() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H115
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H353(void* self, uint32_t eaxIn) {
    lab::rec(353u, self);
    return pass(eaxIn, lab::ret32());
}
__declspec(naked) void M353() {
    __asm {
        push eax
        push ecx
        call H353
        add  esp, 8
        ret
    }
}
int32_t smallSigned(lab::Rng& r, uint32_t span) { return (int32_t)r.below(span) - (int32_t)(span / 2); }
} // namespace

LAB_TEST(0x00477BF0, 260, ZItemWeapon_vf085) {
    lab::EaxThunk th(0x00477BF0);
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&MFtol);
    cm.sites({0x00477C36});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtT, vtO;
    vtSelf.set(203, (void*)&lab::MockPtr<203>::fn);
    vtSelf.set(210, (void*)&lab::MockU32<210>::fn);
    vtSelf.set(219, (void*)&lab::MockU32<219>::fn);
    vtSelf.set(180, (void*)&S180);
    vtT.set(198, (void*)&M198);
    vtO.set(115, (void*)&M115);
    vtO.set(353, (void*)&M353);
    alignas(16) uint8_t arena[0x200];                                    // `this` (+0..0x120) and, in the alias runs, the "system interface" (+0x6A)
    alignas(16) uint8_t sysblk[0x100];
    alignas(16) uint8_t tpl[2][0x40];
    alignas(16) uint8_t owner[0x40];
    g_self = arena;
    g_owner = owner;
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(tpl[0]);
    lab::g_retPtrs.push_back(tpl[1]);
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(tpl[0], sizeof tpl[0]);
    sc.add(tpl[1], sizeof tpl[1]);
    sc.add(owner, sizeof owner);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::fill(c.rng, tpl[0], sizeof tpl[0]);
        lab::fill(c.rng, tpl[1], sizeof tpl[1]);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(arena, 0, vtSelf.slot);
        lab::putp(tpl[0], 0, vtT.slot);
        lab::putp(tpl[1], 0, vtT.slot);
        lab::putp(owner, 0, vtO.slot);
        arena[0xF4] = (c.rng.below(4) == 0) ? (uint8_t)(1 + c.rng.below(255)) : 0;           // busy byte
        if (c.rng.below(6) == 0) lab::put32(arena, 0x9E, 0);
        arena[0xEE] = (c.rng.below(6) == 0) ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::put32(arena, 0x96, c.rng.below(3) == 0 ? 0u : c.rng.u32());
        lab::put32(arena, 0xA7, c.rng.below(3) == 0 ? 0u : c.rng.u32());
        lab::put32(arena, 0xA2, (uint32_t)smallSigned(c.rng, 4000));
        lab::put32(sysblk, 0x38, (uint32_t)smallSigned(c.rng, 120000));
        g_clear9e = c.rng.below(3) == 0;
        const bool alias = c.rng.below(8) == 0;
        sc.globalPtr(0x006A8C64, alias ? (void*)(arena + 0x6A) : (void*)sysblk, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arena); }, [&] { return h2::impl::ZItemWeapon_vf085(arena, k); });
    }
    sc.globalPtr(0x006A8C64, sysblk, 0);
    lab::g_retPtrs.clear();
}
