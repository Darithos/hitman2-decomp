// CLevelControl32b_MissionCompleted -- 0x004FCB60 -- level-control vtable method (mission-completed handler): fetches the engine's global-com object (0x00422260 on [g_pSysInterface]+0x98), makes two virtual calls on it
// with fixed data addresses (slot 8: 0x0068C7CC / 0x0068CF40, then slot 8 again: 0x0068C7B4 / 0x0068CF38) and tail-jumps to the shared body 0x00507330 with ECX = this.
//
//   uint32_t __thiscall CLevelControl32b_MissionCompleted(void* this);        // plain RET, no stack argument (0x00507330 is also a plain-RET thiscall); EAX = 0x00507330's result
//
//   eng = [[0x006A8C64]+0x98];  o = 0x00422260(eng);        // `mov eax,[0x006A8C84] ; ret`, ECX not read; full EAX, unchecked pointer
//   o.vf8(0x0068C7CC, 0x0068CF40);                            // call [vt+0x20]: two stack arguments, RET 8 (pushed 0x0068CF40 first); result dead
//   o.vf8(0x0068C7B4, 0x0068CF38);                            // the vtable is RE-READ (`mov eax,[esi]`); result dead: 0x00507330 writes EAX first (`mov eax,fs:[0]`)
//   return 0x00507330(this);                                // `jmp 0x00507330`, written as call+ret: target takes no stack args (plain RET); EAX = its result
// Slot 8 comes from the call offset 0x20 of the loaded receiver (any class), not from a stored vtable of this class. 0x0068C7xx / 0x0068Cxxx are .data string addresses passed as pointers (h2::gaddr).
// No direct caller (vtable slot only). Verified in the function lab (tests/lab/CLevelControl32b_MissionCompleted.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl32b_MissionCompleted(void* self, void* /*edx*/) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, eng)));
    h2::vcall<uint32_t>(o, 8, h2::gaddr(0x0068C7CC), h2::gaddr(0x0068CF40));
    h2::vcall<uint32_t>(o, 8, h2::gaddr(0x0068C7B4), h2::gaddr(0x0068CF38));
    return h2::callThis<uint32_t>(0x00507330, self);
}

} // namespace h2::impl
