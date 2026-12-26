// FUN_005fb190 -- 0x005FB190 -- called by FUN_005fb090 (0x005FB093): "is the event at +0x286 signalled": WaitForSingleObject(handle, 0) == WAIT_OBJECT_0 (the import 0x0063B074, __stdcall, 2 arguments).
//
//   uint32_t __thiscall FUN_005fb190(void* this);                    // plain RET, no stack argument; EAX = ((0 - r) & 0xFFFFFF00) | (r == 0), r = the API's return value
//
//   h = [this+0x286] ;                                              // loaded first
//   r = [IAT 0x0063B074](h, 0) ;                                    // `push 0 ; push eax ; call dword ptr [0x63B074]`: __stdcall, pops its two arguments; the slot is read at the call
//   neg eax ; sbb al,al ; inc al ; ret                              // neg writes all of EAX (-r); sbb writes AL = 0xFF if r != 0 else 0; inc al: AL = 0 if r != 0 else 1 (no carry into AH)
//
// The IAT slot is read from memory at the call like the original (`call [mem]`); the lab maps the exe with unresolved imports and the test patches the slot with a logging __stdcall mock.
// The IAT slot 0x0063B074 is KERNEL32!WaitForSingleObject (import table of the exe: __stdcall, 2 arguments, RET 8).
// Verified in the function lab (tests/lab/FUN_005fb190.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fb190(void* self, void* /*edx*/) {
    typedef uint32_t(__stdcall * Api)(uint32_t, uint32_t);
    const uint32_t handle = h2::rd<uint32_t>(self, 0x286);
    const uint32_t r = reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B074)))(handle, 0u);
    return ((0u - r) & 0xFFFFFF00u) | (r == 0u ? 1u : 0u);
}

} // namespace h2::impl
