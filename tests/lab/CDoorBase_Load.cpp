// Differential test: CDoorBase_Load (0x004CE330, __thiscall(ZLoadGame* s, DBREAD* d), RET 8) against the original code. EAX compared in full (AL = 1, bits 8..31 = the last count).
// Mocks (every direct callee's own RET n):
//   0x004CC9F0 (RET 8; ZOpeningBase::Load: reads no ECX itself but hands it to 0x004CC9E0, so ECX is logged): logs ECX, s, d.
//   0x0042BE20 (thiscall RET 4, s >> bool&): logs ECX and the pointer, writes one scripted byte through it.
//   0x0042BFA0 (thiscall RET 4, s >> char*&): logs, writes a scripted dword.
//   0x0042BDE0 (thiscall RET 4, s >> int&): logs, writes a scripted dword: a third of the time negative, else -1..3 (the two counts it reads bound the loops; a destination
//              outside this (a frame slot: the original's caller argument slots, the C++ version's locals) is logged as a marker, a field of this by its address).
//   0x004D05D0 (thiscall RET 4, AddProtector): MockU32.   0x00424320 (thiscall RET 4 through its tail jmp 0x00428400; ECX = [sys+0x98]): MockU32, its result is the geometry.
//   vf1 of the REFTAB at this+0x6B (fake vtable written at the unaligned offset 0x6B; RET 4): logs ECX and the ref, returns a pointer into the slot block `refs`.
//   0x004D0CD0 (ECX = s, EDX = geometry (EDX input), RET 4): a __fastcall mock that logs ECX, EDX and the argument (this+0x20), returns a random dword (stored through vf1's slot).
// g_pSysInterface through lab::SysIf (the engine block at +0x98 is the receiver of 0x00424320).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CDoorBase_Load.cpp"

namespace {
alignas(16) uint8_t uide330_self[0x280];
alignas(16) uint8_t uide330_s[0x20];
alignas(16) uint8_t uide330_refs[0x40];

uint32_t __fastcall uide330_M9F0(void* self, void*, uint32_t s, uint32_t d) { lab::rec(0x004CC9F0, self, s, d); return lab::ret32(); }
uint32_t __fastcall uide330_MBE20(void* self, void*, uint8_t* p) { lab::rec(0x0042BE20, self, (uint32_t)(uintptr_t)p); *p = (uint8_t)lab::ret32(); return (uint32_t)(uintptr_t)self; }
uint32_t __fastcall uide330_MBFA0(void* self, void*, uint32_t* p) { lab::rec(0x0042BFA0, self, (uint32_t)(uintptr_t)p); *p = lab::ret32(); return (uint32_t)(uintptr_t)self; }
uint32_t __fastcall uide330_MBDE0(void* self, void*, uint32_t* p) {
    // a field of this is logged by address; a count / id slot is a frame location (the original's are the caller's argument slots, the C++ version's are locals): logged as a marker
    const bool inSelf = (uint8_t*)p >= uide330_self && (uint8_t*)p < uide330_self + sizeof uide330_self;
    lab::rec(0x0042BDE0, self, inSelf ? (uint32_t)(uintptr_t)p : 0x57AC0000u);
    const uint32_t r = lab::ret32();
    *p = (r % 3 == 0) ? (lab::ret32() | 0x80000000u) : (uint32_t)((int32_t)(lab::ret32() % 5u) - 1);
    return (uint32_t)(uintptr_t)self;
}
uint32_t __fastcall uide330_MCD0(void* ecxIn, uint32_t edxIn, uint32_t a) { lab::rec(0x004D0CD0, ecxIn, edxIn, a); return lab::ret32(); }
uint32_t __fastcall uide330_MAdd(void* self, void*, uint32_t ref) { lab::rec(0x6B01, self, ref); return (uint32_t)(uintptr_t)(uide330_refs + 4 * (lab::ret32() % 16)); }

__declspec(noinline) uint32_t uide330_Drive(void* fn, uint32_t ecxv, uint32_t edxv, uint32_t a, uint32_t b) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        push b
        push a
        mov  ecx, ecxv
        mov  edx, edxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x004CE330, 449, CDoorBase_Load) {
    lab::CallMocks cm;
    cm.mock(0x004CC9F0, (void*)&uide330_M9F0);
    cm.mock(0x0042BE20, (void*)&uide330_MBE20);
    cm.mock(0x0042BFA0, (void*)&uide330_MBFA0);
    cm.mock(0x0042BDE0, (void*)&uide330_MBDE0);
    cm.mock(0x004D05D0, (void*)&lab::MockU32<0x004D05D0, uint32_t>::fn);
    cm.mock(0x00424320, (void*)&lab::MockU32<0x00424320, uint32_t>::fn);
    cm.mock(0x004D0CD0, (void*)&uide330_MCD0);
    cm.sites({0x004CE33F, 0x004CE34D, 0x004CE35B, 0x004CE366, 0x004CE374, 0x004CE382, 0x004CE38D, 0x004CE39B, 0x004CE3A6, 0x004CE3B1, 0x004CE3BC, 0x004CE3C7,
              0x004CE3D5, 0x004CE3E3, 0x004CE3F1, 0x004CE3FF, 0x004CE40D, 0x004CE418, 0x004CE423, 0x004CE42E, 0x004CE439, 0x004CE445, 0x004CE459, 0x004CE465,
              0x004CE47E, 0x004CE49E, 0x004CE4B4, 0x004CE4D2});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&uide330_MAdd);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(uide330_self, sizeof uide330_self);
    sc.add(uide330_s, sizeof uide330_s);
    sc.add(uide330_refs, sizeof uide330_refs);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, uide330_self, sizeof uide330_self);
        lab::fill(c.rng, uide330_s, sizeof uide330_s);
        lab::fill(c.rng, uide330_refs, sizeof uide330_refs);
        sys.fill(c.rng);
        lab::putp(uide330_self, 0x6B, vt.slot);
        const uint32_t ecxv = (uint32_t)(uintptr_t)uide330_self, edxv = c.rng.u32(), d = c.rng.u32();
        const uint32_t s = (uint32_t)(uintptr_t)uide330_s;
        lab::Both(c, sc, c.rng.u32(), [&] { return uide330_Drive((void*)0x004CE330, ecxv, edxv, s, d); },
                  [&] { return uide330_Drive((void*)&h2::impl::CDoorBase_Load, ecxv, edxv, s, d); });
    }
}
