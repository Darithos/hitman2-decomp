// FUN_005b5710 -- 0x005B5710 -- iozip.cpp (census r1225, no Ghidra function): virtual method (refs: vtable table 0x0065F418 (stored by code at 0x005B6174 / 0x005B62F0 / ...),
// slot dword 0x0065F42C = slot 5). Forwards to 0x005B50E0(name, &scratch, 0) on the same object with a 28-byte scratch buffer of its own frame.
//
//   uint32_t __thiscall FUN_005b5710(void* this, uint32_t name);   // RET 4; ECX is not read here but handed on unchanged to 0x005B50E0 (`mov ebx,ecx`, RET 0xC): thiscall
//
//   uint8_t scratch[0x1C];                                           // `sub esp,0x1C`, never initialised or read here (an output area of the callee)
//   return this->0x005B50E0(name, scratch, 0);                       // EAX = the callee's result
//
// R2: the scratch buffer has the original's full frame room (0x1C bytes); the lab mock writes all of it. Callee-EAX: 0x005B50E0 writes all of EAX on every path before any
// return (`mov eax,0x10004` is its 6th instruction, no branch before it), so no preload is needed. Size 26 (0x005B5710..0x005B5729; capstone over the exe bytes, NOP filler
// follows the RET 4). Verified in the function lab (tests/lab/FUN_005b5710.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b5710(void* self, void* /*edx*/, uint32_t name) {
    uint8_t scratch[0x1C];
    return h2::callThis<uint32_t>(0x005B50E0, self, name, static_cast<void*>(scratch), 0u);
}

} // namespace h2::impl
