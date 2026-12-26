// ZEngineDataBase::SendPushPopCommand(bool) -- 0x00423420 -- walk the list at this->0x5C and send every element's object a push/pop command.
//
//   uint32_t __thiscall SendPushPopCommand(ZEngineDataBase* this /*, EAX = caller's EAX*/, uint32_t flag);     // RET 4; RETURNS EAX: see below
//
// L = this->0x5C;  if (L == 0) return;                   (read once: it stays in EDI)
// L.vf18(&cookie);                                       (vtable +0x48; one stack arg: the address of a 12-byte local cookie, `sub esp,0xC`; result ignored)
// n = L.vf20(&cookie);                                   (vtable +0x50; the vtable pointer [L] is RE-READ before every call; n = the next element's handle)
// while (cookie[0] != 0) {                               (the first dword of the cookie is re-read after every vf20 call)
//     obj = 0x0040D7D0(n)                                (__thiscall, ECX = the handle, no stack args: handle -> object pointer, 0 when stale)
//     if (obj == 0) L.vf17(&cookie);                     (vtable +0x44: remove the element)
//     else {
//         r = 0x00424330([0x006A8C64]->0x98, obj->0x48)  (__thiscall, 1 stack arg; obj->0x48 is read BEFORE the global)
//         if (r == 0)            L.vf17(&cookie);
//         else if (obj->0x28 != 0) r.vf88(flag);         (vtable +0x160, 1 stack arg: the FULL dword `flag`)
//         else                   obj.vf20(0x40, flag & 0xFF, 0);        (vtable +0x50 of obj, 3 stack args; the byte is zero-extended: `xor ecx,ecx; mov cl,bl`)
//     }
//     n = L.vf20(&cookie);
// }
// return n
//
// EAX AT THE RET (entry-EAX + callee-EAX): the original writes EAX only through its calls.
//   L == 0:     EAX = the caller's EAX (`entryEax`: the hook stub passes it in the 2nd parameter)
//   otherwise:  EAX = the result of the LAST L.vf20 call (the first one when its cookie[0] == 0).
// L.vf20 is a virtual method of a list object of unknown class that may return without writing EAX; then the EAX the original had at the call stays. At EVERY vf20 call site that EAX is
// the ADDRESS OF THE COOKIE (`lea eax,[esp+4]` / `lea eax,[esp+0xC]` right before the push, always entry ESP - 12), a stack address of the original's frame: reproduced as
// `_AddressOfReturnAddress() - 12` and loaded into EAX by a naked thunk (SendPushPopCommand_CallEax1); the lab mock sometimes returns its entry EAX and the test pins the stack so that
// both sides have the same entry ESP. The other callee results are dead or tested in full: 0x0040D7D0 writes the whole of EAX on both exits (`xor eax,eax` / `mov eax,[..]`), 0x00424330 on
// both paths of 0x00428470; the vf18 / vf17 / vf88 / obj.vf20 results are overwritten by the `lea eax,..` that precedes the next vf20 call.
// LOCALS (R2): the cookie is 12 bytes in the original (the callee may write all of it).
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked, once per element that has an object).
// Verified in the function lab (tests/lab/ZEngineDataBase_SendPushPopCommand.cpp), full EAX compared. Not hooked into the game.
#include <intrin.h>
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
__declspec(naked) uint32_t __stdcall SendPushPopCommand_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// L.vf20(&cookie): `mov edx,[edi]` (the vtable pointer, re-read) ; EAX = the original's cookie address (entry ESP - 12) ; call [edx+0x50]
uint32_t listNext(void* list, uint32_t* cookie, uint32_t origCookieAddr) {
    const uint32_t vt = rd<uint32_t>(list, 0);
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x50);
    return SendPushPopCommand_CallEax1(static_cast<uintptr_t>(fn), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(list)), origCookieAddr,
                                       static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cookie)));
}
} // namespace

uint32_t __fastcall ZEngineDataBase_SendPushPopCommand(void* self, uint32_t entryEax, uint32_t flag) {
    // The original's cookie sits at entry ESP - 12 (`sub esp,0xC` then `push edi`: lea [esp+4]); _AddressOfReturnAddress() is the entry ESP.
    const uint32_t origCookieAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_AddressOfReturnAddress())) - 12u;
    void* const list = rdp(self, 0x5C);
    if (list == nullptr) return entryEax;
    uint32_t cookie[3];                                                 // the original's 12-byte local
    h2::vcall<void>(list, 18, &cookie[0]);
    uint32_t n = listNext(list, &cookie[0], origCookieAddr);
    if (cookie[0] == 0u) return n;
    do {
        void* const obj = h2::callThis<void*>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(n)));
        if (obj == nullptr) {
            h2::vcall<void>(list, 17, &cookie[0]);
        } else {
            const uint32_t ref = rd<uint32_t>(obj, 0x48);
            void* const helper = rdp(h2::gp(0x006A8C64), 0x98);
            void* const r = h2::callThis<void*>(0x00424330, helper, ref);
            if (r == nullptr) {
                h2::vcall<void>(list, 17, &cookie[0]);
            } else if (rd<uint32_t>(obj, 0x28) != 0u) {
                h2::vcall<void>(r, 88, flag);
            } else {
                h2::vcall<void>(obj, 20, 0x40u, flag & 0xFFu, 0u);
            }
        }
        n = listNext(list, &cookie[0], origCookieAddr);
    } while (cookie[0] != 0u);
    return n;
}

} // namespace h2::impl
