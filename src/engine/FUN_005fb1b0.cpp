// FUN_005fb1b0 -- 0x005FB1B0 -- shutdown method of the engine-database worker object (enginedatabase.cpp): free the buffer at this+0x28E, then signal the worker thread's event and wait (5 s) for the thread.
//
//   uint32_t __thiscall FUN_005fb1b0(void* this);       // plain RET, no stack argument; EAX = 0 when there is no thread handle, else the result of WaitForSingleObject (in full)
//
//   if ((p = [this+0x28E]) != 0) { 0x005A1A7E(p); [this+0x28E] = 0; }          // __cdecl, one argument (`add esp,4` after the call; RET plain): the free routine
//   if ([this+0x282] != 0) {                                                    // the thread handle
//       SetEvent([this+0x28A]);                                                 // call [0x0063B1CC]  (IAT slot of KERNEL32!SetEvent, __stdcall, 1 argument)
//       return WaitForSingleObject([this+0x282] /* re-read */, 0x1388);         // call [0x0063B074]  (IAT slot of KERNEL32!WaitForSingleObject, __stdcall, 2 arguments)
//   }
//   return 0;                                                                   // EAX = the `test eax,eax` operand = [this+0x282] = 0
// The IAT slots are read at the call like the original's `call [mem]`. The lab maps the exe with unresolved imports: the test patches both slots with logging __stdcall mocks (the real APIs never
// run; limit in the test header). Callers are not checked (vtable / direct callers unknown): convention taken from the asm (ECX read first, plain RET, no stack argument read).
// Verified in the function lab (tests/lab/FUN_005fb1b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fb1b0(void* self, void* /*edx*/) {
    const uint32_t buf = h2::rd<uint32_t>(self, 0x28E);
    if (buf != 0u) {
        h2::callCdecl<uint32_t>(0x005A1A7E, buf);
        h2::wr<uint32_t>(self, 0x28E, 0u);
    }
    if (h2::rd<uint32_t>(self, 0x282) == 0u) return 0u;
    typedef uint32_t(__stdcall * SetEventFn)(uint32_t);
    typedef uint32_t(__stdcall * WaitFn)(uint32_t, uint32_t);
    const uint32_t ev = h2::rd<uint32_t>(self, 0x28A);
    reinterpret_cast<SetEventFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1CC)))(ev);
    const uint32_t th = h2::rd<uint32_t>(self, 0x282);
    return reinterpret_cast<WaitFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B074)))(th, 0x1388u);
}

} // namespace h2::impl
