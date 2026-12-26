// ZItemTemplate::vf191 -- 0x004732D0 -- getter: return the dword at this+0x78.
//
//   uint32_t __thiscall ZItemTemplate_vf191(ZItemTemplate* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0x78] ; ret`: all of EAX is the loaded dword. Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplate_vf191.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf191(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x78);
}

} // namespace h2::impl
