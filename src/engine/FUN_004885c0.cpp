// FUN_004885c0 -- 0x004885C0 -- write the first dword of this into a save stream: stream << [this]. Only caller: CActionController_Save (0x00488D2C), `add ecx,0x76 ; push stream ; call`.
//
//   uint32_t __thiscall FUN_004885c0(void* this, void* stream);   // RET 4; EAX = the result of 0x0042BDC0 (the stream pointer, all of EAX)
//
//   return 0x0042BDC0(stream, [this]);    // operator<<(ZSaveGame* this = stream (ECX = [esp+4]), int value = [this] (pushed), RET 4); `push eax ; call ; ret 4`
//
// Callee-EAX: 0x0042BDC0 calls the stream's vtable slot 4 and then ends `mov eax,esi`: EAX = its receiver (the stream), written on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004885c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004885c0(void* self, void* /*edx*/, void* stream) {
    const uint32_t value = h2::rd<uint32_t>(self, 0);
    return h2::callThis<uint32_t>(0x0042BDC0, stream, value);
}

} // namespace h2::impl
