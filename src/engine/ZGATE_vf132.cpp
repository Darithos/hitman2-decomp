// ZGATE vtable slot 132 -- 0x0043A960 -- "open" the gate: clear the byte at +0x51, set the byte at +0x18, and call vf132 on every object the helper list at this->0x49 returns.
//
//   uint32_t __thiscall ZGATE_vf132(ZGATE* this /*, EAX = caller's EAX*/);        // plain RET, no stack args; RETURNS EAX (callers read it): see below
//
// if (this->0x51 == 0) return;                          (byte; the dword at +0x49 is unaligned)
// L = this->0x49;  this->0x51 = 0;  this->0x18 = 1;      (L is read BEFORE the two byte stores)
// if (L == 0) return;
// L.vf18(&cookie);                                       (vtable +0x48, 1 stack arg: the address of a 12-byte local cookie, `sub esp,0xC`; result ignored)
// n = this->0x49.vf20(&cookie);                          (vtable +0x50; this->0x49 RE-READ; n = the next element's reference, EAX at the call = the vtable pointer)
// while (cookie[0] != 0) {                               (the first dword of the cookie is RE-READ after every vf20 call)
//     obj = 0x00424330([0x006A8C64]->0x98, n);           (__thiscall, 1 stack arg: reference -> object, full EAX: the n pushed is the EAX of the last vf20)
//     if (obj) obj.vf132();                              (vtable +0x210, no args; result ignored: EAX is overwritten by the next `mov eax,[ecx]`)
//     n = this->0x49.vf20(&cookie);                      (this->0x49 re-read each time)
// }
// return n  (see below)
//
// EAX AT THE RET (entry-EAX + callee-EAX): the original never writes EAX except through `mov al,[this+0x51]` (AL only) and the results of the calls.
//   this->0x51 == 0:                      EAX = (entryEax & 0xFFFFFF00) | 0
//   L == 0 (this->0x51 was non-zero):     EAX = (entryEax & 0xFFFFFF00) | this->0x51 (the value read before it was cleared)
//   otherwise:                            EAX = the result of the LAST vf20 call (the first one when its cookie[0] == 0)
// vf20 is a virtual method of a list object of unknown class that may return without writing EAX, in which case the caller's EAX (here the vtable pointer, `mov eax,[ecx]` sits right
// before the call) stays: the vf20 calls go through a naked thunk that loads ECX and EAX like the original (ZGATE_vf132_CallEax1); the lab mock sometimes returns its entry EAX.
// 0x00424330 (`mov ecx,[ecx+4]; jmp 0x00428470`) writes the whole of EAX on both paths of 0x00428470, so a plain call is exact there.
// LOCALS (R2): the cookie is 12 bytes in the original (the vf18/vf20 callee may write all of it).
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked, read once per element).
// Verified in the function lab (tests/lab/ZGATE_vf132.cpp), full EAX compared (entry EAX through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZGATE_vf132_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// vf20 of the list object `it`: the original does `mov eax,[ecx]` (the vtable pointer) and `call [eax+0x50]`, so EAX = the vtable pointer at the call
uint32_t listNext(void* it, uint32_t* cookie) {
    const uint32_t vt = rd<uint32_t>(it, 0);
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x50);
    return ZGATE_vf132_CallEax1(static_cast<uintptr_t>(fn), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)), vt, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cookie)));
}
} // namespace

uint32_t __fastcall ZGATE_vf132(void* self, uint32_t entryEax) {
    const uint32_t flag = rd<uint8_t>(self, 0x51);
    if (flag == 0u) return entryEax & 0xFFFFFF00u;
    void* const list = rdp(self, 0x49);
    wr<uint8_t>(self, 0x51, 0);
    wr<uint8_t>(self, 0x18, 1);
    if (list == nullptr) return (entryEax & 0xFFFFFF00u) | flag;
    uint32_t cookie[3];                                                 // the original's 12-byte local
    h2::vcall<void>(list, 18, &cookie[0]);
    uint32_t n = listNext(rdp(self, 0x49), &cookie[0]);
    if (cookie[0] == 0u) return n;
    do {
        void* const helper = rdp(h2::gp(0x006A8C64), 0x98);
        void* const obj = h2::callThis<void*>(0x00424330, helper, n);
        if (obj != nullptr) h2::vcall<void>(obj, 132);
        n = listNext(rdp(self, 0x49), &cookie[0]);
    } while (cookie[0] != 0u);
    return n;
}

} // namespace h2::impl
