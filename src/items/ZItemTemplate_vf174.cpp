// ZItemTemplate::vf174 -- 0x0047C600 -- getter: return the dword at this+0x6C.
//
//   uint32_t __thiscall ZItemTemplate_vf174(ZItemTemplate* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0x6C] ; ret`: all of EAX is the loaded dword. Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplate_vf174.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf174(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x6C);
}

} // namespace h2::impl
