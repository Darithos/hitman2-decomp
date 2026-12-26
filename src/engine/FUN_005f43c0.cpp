// FUN_005f43c0 -- 0x005F43C0 -- query the DirectSound object at this+0xA274 for its capabilities (IDirectSound::GetCaps, slot 4) and, on a failing HRESULT, hand it to the DirectX error logger.
//
//   uint32_t __thiscall FUN_005f43c0(void* this);                   // plain RET, no stack argument; EAX = 0 (success) or the result of 0x005FC2E0 (see below)
//
//   obj = [this+0xA274] ;                              // used unchecked
//   caps[0x60] ; caps.dwSize = 0x60 ;                  // `sub esp,0x60` is the whole frame: the callee may write all 0x60 bytes (R2)
//   hr = obj->GetCaps(caps);                           // `mov ecx,[obj] ; push &caps ; push obj ; call [ecx+0x10]`: COM, __stdcall with obj on the stack (RET 8 = two arguments),
//                                                      // ECX = the vtable pointer (replicated: the call goes through a __fastcall cast)
//   if (hr == 0) return 0;                             // `test eax,eax ; jz`: EAX = 0 exactly
//   return 0x005FC2E0(hr, 0x0069D828);                 // `mov edx,0x69d828 ; mov ecx,eax ; call`: register convention (ECX = HRESULT, EDX = the address of a global, .data), no stack
//                                                      // argument (plain RET); the result stays in EAX
// EAX AT THE RET: 0 when the GetCaps call returns 0, else the EAX of 0x005FC2E0. That function writes EAX completely on every path (`mov eax,edx` ... `xor eax,eax` before any branch; only
// the AX word is changed afterwards), so a plain call returns the right value; the virtual call's own result reaches EAX only as 0.
// No direct caller: referenced only from the vtable cell 0x00661F10 (slot, thiscall by convention). The vtable slot 4 of the DirectSound interface is not our code (another DLL).
// Verified in the function lab (tests/lab/FUN_005f43c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f43c0(void* self, void* /*edx*/) {
    uint8_t caps[0x60];
    void* const obj = h2::rdp(self, 0xA274);
    h2::wr<uint32_t>(caps, 0, 0x60u);
    void* const vt = h2::rdp(obj, 0);
    void* const fn = h2::rdp(vt, 0x10);
    const uint32_t hr = reinterpret_cast<uint32_t(__fastcall*)(void*, void*, void*, void*)>(fn)(vt, nullptr, obj, caps);
    if (hr == 0u) return 0u;
    return reinterpret_cast<uint32_t(__fastcall*)(uint32_t, void*)>(h2::resolveCall(0x005FC2E0))(hr, h2::gaddr(0x0069D828));
}

} // namespace h2::impl
