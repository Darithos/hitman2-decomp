// ZItemTemplate::vf173 -- 0x004732C0 -- getter: return the dword at this+0x68.
//
//   uint32_t __thiscall ZItemTemplate_vf173(ZItemTemplate* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0x68] ; ret`: all of EAX is the loaded dword. Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplate_vf173.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf173(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x68);
}

} // namespace h2::impl
