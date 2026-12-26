// ZAllocMany vtable slot 192 -- 0x0042C2B0 -- add the flags in `mask` (only those not yet set in this+0x24 and inside 0x58) to this+0x20 / this+0x24 and queue the object for the update lists.
//
//   uint32_t __thiscall ZAllocMany_vf192(ZAllocMany* this, uint32_t mask);   // RET 4; EAX: see below
//
// eax = ~this->0x24 & 0x58;  m = mask & eax;                              // m = the flags that are new
// if (m == 0) return eax;                                                 // EAX = ~this->0x24 & 0x58
// this->0x20 |= m;                                                        // old value of this->0x48 is read before this store, as in the original
// base = 0x00424320([[0x006A8C64] + 0x98] /*ECX*/, this->0x48);           // GeomRefToBasePtr, __thiscall, 1 stack arg; g_pSysInterface is a global POINTER, used unchecked
// f = base->0x3C;  e = f >> 10;  e = (e & 0xFFFFFF00) | (~e & 0xFF);       // `shr eax,10 ; not al`
// if ((e & 1) == 0) return e;                                             // (= bit 10 of the flags is set) EAX = e
// this->0x24 |= m;
// if (m & 8) {                                                            // test bl,8
//     sys = [0x006A8C64]; t = sys->0x98;                                  // sys is read ONCE here and kept in EBP across the __ftol call
//     n = __ftol(float(t->0xADC) * float(this->0x14) * float(-1024.0f))   // the real 0x005A145C (truncating FISTP): FLD m32 ; FMUL m32 ; FMUL m32 in one x87 chain
//     this->0x18 = sys->0x38 - n;                                         // sys->0x38 is read AFTER the call
//     (the original first compares &this->0x18 with the address of its own stack argument and skips the three lines above when they are equal; a real object can never overlap the
//      callee's stack slot, so that test is not reproduced here and the lab cannot make it true)
//     t = [[0x006A8C64] + 0x98];  t->0xADC = float(t->0xADC + 0.1f);      // FLD m32 ; FADD m32 ; FSTP m32   (global re-read)
//     t = [[0x006A8C64] + 0x98];                                          // global re-read
//     if (float(1.0f) <= t->0xADC  [fcomp: not (const > mem)])  t->0xADC = 0;   // FLD 1.0 ; FCOMP [t+0xADC] ; FNSTSW AX ; test ah,0x41 ; jp skip  -> store when exactly one of C0 / C3 is set
// }
// 0x00422910([[0x006A8C64] + 0x98] /*ECX*/, this, m);                      // AddEventToUpdateLists, __thiscall, 2 stack args (RET 8); global read once more
// return EAX of that call;                                                // the callee writes the full EAX on every path (it ends with the loop's `and eax,0x48` / shifted value = 0)
// Callee-EAX: 0x00424320 is `mov ecx,[ecx+4]; jmp 0x00428400`; 0x00428400 writes the full EAX on every path (xor eax,eax / the table entry), and its result is only dereferenced.
// 0x005A145C (__ftol) writes the full EAX (`mov eax,[ebp-0xC]`). 0x00422910 (AddEventToUpdateLists) writes EAX on every path (checked: the path ends in the loop exit with EAX = 0),
// so a plain call returns its result.
// x87: the float sequences are executed by the same instructions as the original's, in small naked helpers (rounding, signalling NaN quieting and the sticky flags are the same as in the game).
// Globals: 0x006A8C64 (pointer), read 2 (m & 8 == 0) or 5 (m & 8) times. Verified in the function lab (tests/lab/ZAllocMany_vf192.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// n = __ftol(*pa * *pb * [0x63BC1C]):  FLD m32 [pa] ; FMUL m32 [pb] ; FMUL m32 [0x63BC1C] ; call fnFtol  (EAX = low dword of the truncated value)
__declspec(naked) uint32_t __stdcall ZAllocMany_vf192_Ftol(uintptr_t fnFtol, const void* pa, const void* pb) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        fld  dword ptr [ecx]
        fmul dword ptr [edx]
        mov  ecx, 0x0063BC1C
        fmul dword ptr [ecx]
        call eax
        ret  12
    }
}
// *p = float(*p + [0x63F4BC]):  FLD m32 [p] ; FADD m32 ; FSTP m32 [p]
__declspec(naked) void __stdcall ZAllocMany_vf192_Add(void* p) {
    __asm {
        mov  edx, [esp + 4]
        fld  dword ptr [edx]
        mov  ecx, 0x0063F4BC
        fadd dword ptr [ecx]
        fstp dword ptr [edx]
        ret  4
    }
}
// returns the x87 status word of  FLD m32 [0x63B7E8] ; FCOMP m32 [p] ; FNSTSW AX  (zero-extended)
__declspec(naked) uint32_t __stdcall ZAllocMany_vf192_Cmp(const void* p) {
    __asm {
        mov    edx, [esp + 4]
        mov    ecx, 0x0063B7E8
        fld    dword ptr [ecx]
        fcomp  dword ptr [edx]
        fnstsw ax
        movzx  eax, ax
        ret    4
    }
}
} // namespace

uint32_t __fastcall ZAllocMany_vf192(void* self, void* /*edx*/, uint32_t mask) {
    uint32_t eax = ~h2::rd<uint32_t>(self, 0x24) & 0x58u;
    const uint32_t m = mask & eax;
    if (m == 0u) return eax;
    const uint32_t oldFlags = h2::rd<uint32_t>(self, 0x20);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x48);
    h2::wr<uint32_t>(self, 0x20, oldFlags | m);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const base = h2::callThis<const void*>(0x00424320, helper, ref);
    eax = (h2::rd<uint32_t>(base, 0x3C) >> 10) ^ 0xFFu;                                // shr eax,10 ; not al
    if ((eax & 1u) == 0u) return eax;
    const uint32_t f24 = h2::rd<uint32_t>(self, 0x24);
    h2::wr<uint32_t>(self, 0x24, f24 | m);
    if ((m & 8u) != 0u) {
        uint8_t* const edi = static_cast<uint8_t*>(self) + 0x18;
        {
            void* const sys = h2::gp(0x006A8C64);                                      // mov ebp,[0x6A8C64]
            uint8_t* const t = static_cast<uint8_t*>(h2::rdp(sys, 0x98));
            const uint32_t n = ZAllocMany_vf192_Ftol(h2::resolveCall(0x005A145C), t + 0xADC, static_cast<uint8_t*>(self) + 0x14);
            const uint32_t sysTime = h2::rd<uint32_t>(sys, 0x38);
            h2::wr<uint32_t>(edi, 0, sysTime - n);
        }
        uint8_t* const t1 = static_cast<uint8_t*>(h2::rdp(h2::gp(0x006A8C64), 0x98));
        ZAllocMany_vf192_Add(t1 + 0xADC);
        uint8_t* const t2 = static_cast<uint8_t*>(h2::rdp(h2::gp(0x006A8C64), 0x98));
        const uint32_t cc = (ZAllocMany_vf192_Cmp(t2 + 0xADC) >> 8) & 0x41u;           // test ah,0x41 ; jp: store only when exactly one of C0 / C3 is set
        if (cc == 0x01u || cc == 0x40u) h2::wr<uint32_t>(t2, 0xADC, 0u);
    }
    const void* const helper3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00422910, helper3, self, m);
}

} // namespace h2::impl
