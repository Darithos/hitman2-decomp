// CCutSequenceEvent_LoadInit -- 0x00493F50 -- read the frame number of the event from a record stream cursor and store it at this+0x72. Vtable slot 38 of the CCutSequenceEvent
// family; called directly (`call 0x00493F50`) by the LoadInit overrides at 0x00494537, 0x004947F9, 0x00495C39, 0x00496A67 and 0x00496D07.
//
//   uint32_t __thiscall CCutSequenceEvent_LoadInit(void* this, void* cursor);   // RET 4; EAX = the value read (all of EAX)
//
//   v = 0x005C1330(cursor);        // __thiscall (ECX = the cursor pointer, the argument), no stack argument, plain RET: reads one typed value at *cursor and advances *cursor
//   [this+0x72] = v;
//   return v;                      // EAX is left as the callee returned it
//
// Callee-EAX: every `ret` of 0x005C1330 is preceded by `mov eax,edx` (the value), so EAX is written in full on every path. No preload thunk needed.
// Verified in the function lab (tests/lab/CCutSequenceEvent_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceEvent_LoadInit(void* self, void* /*edx*/, void* cursor) {
    const uint32_t v = h2::callThis<uint32_t>(0x005C1330, cursor);
    h2::wr<uint32_t>(self, 0x72, v);
    return v;
}

} // namespace h2::impl
