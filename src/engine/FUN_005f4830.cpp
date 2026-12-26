// FUN_005f4830 -- 0x005F4830 -- unlock the DirectSound buffer at this+0x63CA (IDirectSoundBuffer::Unlock, slot 19) with the four arguments; log a failing HRESULT.
//
//   uint32_t __thiscall FUN_005f4830(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; EAX = 0 or the result of 0x005FC2E0
//
//   obj = [this+0x63CA] ;                              // used unchecked
//   hr = obj->Unlock(a1, a2, a3, a4);                  // `push a4 ; push a3 ; push a2 ; push a1 ; push obj ; call [ecx+0x4C]`, ECX = [obj]: COM, __stdcall with obj on the stack (RET 0x14 =
//                                                      // five arguments), ECX = the vtable pointer (replicated through a __fastcall cast)
//   if (hr == 0) return 0;                             // EAX = 0 exactly
//   return 0x005FC2E0(hr, 0x0069DA14);                 // register convention (ECX = HRESULT, EDX = address of a global), no stack argument; the result stays in EAX
// EAX AT THE RET: 0, or the EAX of 0x005FC2E0 (it writes all of EAX on every path: `mov eax,edx` ... `xor eax,eax` before any branch), so a plain call returns the right value.
// No direct caller: referenced only from the vtable cell 0x00661FC8. Verified in the function lab (tests/lab/FUN_005f4830.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f4830(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    void* const obj = h2::rdp(self, 0x63CA);
    void* const vt = h2::rdp(obj, 0);
    void* const fn = h2::rdp(vt, 0x4C);
    const uint32_t hr = reinterpret_cast<uint32_t(__fastcall*)(void*, void*, void*, uint32_t, uint32_t, uint32_t, uint32_t)>(fn)(vt, nullptr, obj, a1, a2, a3, a4);
    if (hr == 0u) return 0u;
    return reinterpret_cast<uint32_t(__fastcall*)(uint32_t, void*)>(h2::resolveCall(0x005FC2E0))(hr, h2::gaddr(0x0069DA14));
}

} // namespace h2::impl
