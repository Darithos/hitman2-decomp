// FUN_00425c40 -- 0x00425C40 -- eventlist.cpp: virtual forwarder, asks the owned object at this+0x14 through 0x00472240 (a `mov eax,[ecx+4] ; ret` getter).
//
//   uint32_t __thiscall FUN_00425c40(void* this);   // plain RET (the target's), no stack arguments; EAX = the result of 0x00472240
//
//   mov ecx,dword ptr [ecx+0x14]
//   jmp 0x00472240                ; tail jump
//
// Referenced only as slot 19 of the vtable 0x0063F598 (dword at 0x0063F5E4; slot counted from 0x0063F598, the address the constructor 0x004259C0 and the destructor
// 0x00425C00 store into [this]); no direct caller, no immediate in .text. The class has no name in data/classes.json. Convention: reads ECX first; the target
// 0x00472240 (`mov eax,dword ptr [ecx+4] ; ret`, 4 bytes) reads only ECX, no stack argument, no EDX, and ends in a plain RET = __thiscall without stack arguments.
// tail jmp 0x00472240 as call: target takes no stack args (RET). EAX: the target writes all of EAX on its only path (`mov eax,[ecx+4]`), so the call result is
// returned as is (no EAX preload needed; direct call, not virtual).
// Verified in the function lab (tests/lab/FUN_00425c40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00425c40(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
}

} // namespace h2::impl
