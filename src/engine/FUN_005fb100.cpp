// FUN_005fb100 -- 0x005FB100 -- start method of the engine-database worker object (enginedatabase.cpp): create two events and the worker thread, raise the thread's priority.
//
//   uint32_t __thiscall FUN_005fb100(void* this);       // plain RET, no stack argument; EAX = (SetThreadPriority's EAX & 0xFFFFFF00) | 1  (`mov al,1` after the API call)
//
//   h = CreateEventA(0, 1, 0, 0);  [this+0x286] = h;                      // call edi, EDI = [0x0063B078] (IAT slot of KERNEL32!CreateEventA, __stdcall, 4 arguments), read ONCE
//   h = CreateEventA(0, 0, 0, 0);  [this+0x28A] = h;
//   t = CreateThread(0, 0, 0x005FB200, this, 0, &tid);  [this+0x282] = t;  // call [0x0063B1C0] (IAT slot of CreateThread, __stdcall, 6 arguments); tid = the 4-byte stack slot of `push ecx`
//   r = SetThreadPriority(t, 2);                                           // call [0x0063B1C4] (__stdcall, 2 arguments)
//   return (r & 0xFFFFFF00) | 1;
// The thread routine 0x005FB200 is passed as an address (not called). The lab maps the exe with unresolved imports: the test patches the three IAT slots with logging __stdcall mocks (the real APIs
// never run, no thread is ever created; limit in the test header). The mock of CreateThread writes the thread-id slot (4 bytes, the whole region the original reserves).
// Verified in the function lab (tests/lab/FUN_005fb100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fb100(void* self, void* /*edx*/) {
    typedef uint32_t(__stdcall * CreateEventFn)(uint32_t, uint32_t, uint32_t, uint32_t);
    typedef uint32_t(__stdcall * CreateThreadFn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t*);
    typedef uint32_t(__stdcall * SetPrioFn)(uint32_t, uint32_t);
    uint32_t tid;                                            // `push ecx` at entry: a 4-byte slot
    const CreateEventFn createEvent = reinterpret_cast<CreateEventFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B078)));
    h2::wr<uint32_t>(self, 0x286, createEvent(0u, 1u, 0u, 0u));
    h2::wr<uint32_t>(self, 0x28A, createEvent(0u, 0u, 0u, 0u));
    const uint32_t t = reinterpret_cast<CreateThreadFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1C0)))(
        0u, 0u, 0x005FB200u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 0u, &tid);
    h2::wr<uint32_t>(self, 0x282, t);
    const uint32_t r = reinterpret_cast<SetPrioFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1C4)))(t, 2u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
