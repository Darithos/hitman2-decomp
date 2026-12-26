// FUN_0040b070 -- 0x0040B070 -- destructor body: set the vtable pointer to 0x0063B834, run 0x0040B180(this) and 0x0040B0A0(this), then free this->0xC when this->0x42 has bit 1 set and it is non-null.
//
//   uint32_t __thiscall FUN_0040b070(void* this);                   // plain RET, no stack argument (caller 0x0040A274: `mov ecx,esi ; call`)
//
//   this->0 = 0x0063B834 ;
//   r1 = 0x0040B180(this) ;                  // __thiscall RET (no stack arg); EAX at the call = our entry EAX (nothing wrote it), and the callee can return without writing EAX
//   r2 = 0x0040B0A0(this) ;                  // same; EAX at the call = r1
//   if (!(this->0x42 & 2)) return r2 ; p = this->0xC ; if (p == 0) return r2 ;
//   return operator_delete(p) ;              // 0x004029D0, __cdecl 1 argument; EAX at the call = r2
// EAX RULE (callee-EAX): 0x0040B180 and 0x0040B0A0 both return without touching EAX when their member (this+0x4E / this+0x25) is 0, and 0x004029D0 can too, so every call goes through a
// naked thunk that preloads EAX like the original (chain: entryEax -> r1 -> r2); `entryEax` is the second parameter (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_0040b070.cpp: the three callees mocked with naked EAX pass-throughs). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,self ; mov eax,eaxIn ; call fn (a __thiscall callee without stack arguments, `fn` = the lab-resolvable address)
__declspec(naked) uint32_t __stdcall FUN_0040b070_ThisEax(uintptr_t /*fn*/, void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov edx, [esp + 4]
        mov ecx, [esp + 8]
        mov eax, [esp + 12]
        call edx
        ret 12
    }
}
// mov eax,eaxIn ; push arg ; call fn ; add esp,4   (a __cdecl callee with one stack argument)
__declspec(naked) uint32_t __stdcall FUN_0040b070_CdeclEax(uintptr_t /*fn*/, uint32_t /*eaxIn*/, void* /*arg*/) {
    __asm {
        mov edx, [esp + 4]
        mov eax, [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add esp, 4
        ret 12
    }
}
} // namespace

uint32_t __fastcall FUN_0040b070(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0063B834u);
    const uint32_t r1 = FUN_0040b070_ThisEax(h2::resolveCall(0x0040B180), self, entryEax);
    const uint32_t r2 = FUN_0040b070_ThisEax(h2::resolveCall(0x0040B0A0), self, r1);
    if ((h2::rd<uint8_t>(self, 0x42) & 2u) == 0u) return r2;
    void* const p = h2::rdp(self, 0x0C);
    if (p == nullptr) return r2;
    return FUN_0040b070_CdeclEax(h2::resolveCall(0x004029D0), r2, p);
}

} // namespace h2::impl
