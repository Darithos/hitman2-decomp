// ZItemTemplate::vf172 -- 0x004732A0 -- getter: return the dword at this+0x64.
//
//   uint32_t __thiscall ZItemTemplate_vf172(ZItemTemplate* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0x64] ; ret`: all of EAX is the loaded dword. Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplate_vf172.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf172(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x64);
}

} // namespace h2::impl
