// FUN_005f47a0 -- 0x005F47A0 -- read the play cursor of the DirectSound buffer at this+0x63CA (IDirectSoundBuffer::GetCurrentPosition, slot 4); log a failing HRESULT. Returns the cursor.
//
//   uint32_t __thiscall FUN_005f47a0(void* this);                   // plain RET, no stack argument; EAX = the play cursor written by the call (a dword read back from the stack frame)
//
//   obj = [this+0x63CA] ;                              // used unchecked
//   loc[2] ;                                           // `sub esp,8`: loc[0] at [esp], loc[1] at [esp+4]
//   hr = obj->GetCurrentPosition(&loc[0], &loc[1]);    // `push &loc[1] ; push &loc[0] ; push obj ; call [ecx+0x10]` with ECX = [obj]: COM, __stdcall with obj on the stack (RET 12 = three
//                                                      // arguments), ECX = the vtable pointer (replicated through a __fastcall cast)
//   if (hr) 0x005FC2E0(hr, 0x0069D9D0);                // register convention (ECX = HRESULT, EDX = address of a global), no stack argument; result dead
//   return loc[0];                                     // `mov eax,[esp]` after the calls: the whole dword
// R2: the original's frame holds exactly the two dwords. The locals are zero-initialised here; the original leaves them as they were on the stack, so when GetCurrentPosition fails WITHOUT
// writing them the original returns stack junk and this version 0 (not reproducible; harmless).
// No direct caller: referenced only from the vtable cell 0x00661F8C. Verified in the function lab (tests/lab/FUN_005f47a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f47a0(void* self, void* /*edx*/) {
    uint32_t loc[2] = {0u, 0u};
    void* const obj = h2::rdp(self, 0x63CA);
    void* const vt = h2::rdp(obj, 0);
    void* const fn = h2::rdp(vt, 0x10);
    const uint32_t hr = reinterpret_cast<uint32_t(__fastcall*)(void*, void*, void*, void*, void*)>(fn)(vt, nullptr, obj, &loc[0], &loc[1]);
    if (hr != 0u) reinterpret_cast<uint32_t(__fastcall*)(uint32_t, void*)>(h2::resolveCall(0x005FC2E0))(hr, h2::gaddr(0x0069D9D0));
    return *static_cast<volatile uint32_t*>(&loc[0]);
}

} // namespace h2::impl
