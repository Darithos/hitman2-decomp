// FUN_005435d0 -- 0x005435D0 -- winevents.h (module guess): compiler-generated _atexit destructor of a guarded static object: when bit 0 of the guard byte 0x006B0284 is clear,
// set it and destroy the object at 0x006B0288 (0x005B28D0, a string/buffer destructor: __thiscall, no stack argument).
//
//   uint32_t __cdecl FUN_005435d0(void);    // plain RET, no stack argument, ECX never read (registered by `push 0x005435D0 ; call _atexit` at 0x005435C0)
//
//   cl = [0x006B0284]; al = 1;
//   if (cl & 1) return;                               // EAX = (caller's EAX & 0xFFFFFF00) | 1: only AL written -> `entryEax`
//   [0x006B0284] = cl | 1;
//   jmp 0x005B28D0 (ECX = 0x006B0288)                 // tail jump; EAX = the target's EAX
//
// tail jmp 0x005B28D0 as call: target takes no stack args (plain RET; its paths `push eax ; call [edx+0xc] ; ret` and `call 0x5A0D12 ; pop ecx ; ret` balance their own pushes).
// The target writes EAX at its first instruction (`mov eax,[ecx]`) and reads EDX only after writing it, so the EAX/EDX it is entered with are dead: no preload needed.
// Declared __fastcall(ECX unread, entryEax): no stack arguments, so it matches the original's cdecl void(void) shape.
// Global: 0x006B0284 (1 byte, read + written); 0x006B0288 only passed by address.
// Verified in the function lab (tests/lab/FUN_005435d0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005435d0(void* /*ecx*/, uint32_t entryEax) {
    const uint8_t cl = h2::g<uint8_t>(0x006B0284);
    if (cl & 1u) return (entryEax & 0xFFFFFF00u) | 1u;
    h2::gset<uint8_t>(0x006B0284, static_cast<uint8_t>(cl | 1u));
    return h2::callThis<uint32_t>(0x005B28D0, h2::gaddr(0x006B0288));
}

} // namespace h2::impl
