// FUN_00619350 -- 0x00619350 -- (renderbase.cpp) destructor body of the small handle-holding object built by FUN_006192e0: store the vtable 0x00663F9C and close the handle at +5 when it is set.
//
//   uint32_t __thiscall FUN_00619350(void* this);     // plain RET, no stack argument, ECX read; EAX = RegCloseKey's result when a handle was closed, else the caller's EAX unchanged (entryEax)
//
//   this[0] = 0x00663F9C (vtable; no virtual call is made here, so no slot number is used) ; h = [this+5] (dword, unaligned) ;
//   if (h != 0) return RegCloseKey(h);          // `push h ; call dword ptr [0x0063B004]`: IAT slot of ADVAPI32!RegCloseKey, __stdcall, one argument, LONG result (all of EAX)
//   return entryEax;                            // the original never writes EAX on this path
// EAX AT THE RET: either the API's EAX (it is the last instruction before the `ret`; a Windows API writes all of EAX) or, when the handle is 0, nothing was written: the second parameter
// is `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX). The IAT slot is read at the call, like the original's `call [mem]`.
// Verified in the function lab (tests/lab/FUN_00619350.cpp: the IAT slot is patched with a __stdcall mock; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00619350(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x00663F9Cu);
    const uint32_t handle = h2::rd<uint32_t>(self, 0x5);
    if (handle == 0) return entryEax;
    typedef uint32_t(__stdcall * Api)(uint32_t);
    return reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B004)))(handle);
}

} // namespace h2::impl
