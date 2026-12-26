// FUN_00566800 -- 0x00566800 -- guardarbiter_if.cpp (census r1225, no Ghidra function): a callback method (ref: `push 0x00566800 ; mov ecx,edi ; call 0x005661D0` at 0x005663A3,
// which registers it). Copies the dword at g_pSysInterface+0x38 into [this->field14 + 0x2C] unless that is the same address.
//
//   uint32_t __thiscall FUN_00566800(void* this, uint32_t unused);   // RET 4 (the argument is never read); reads ECX ([ecx+0x14]): thiscall
//
//   src = g_pSysInterface + 0x38 ;  dst = [this+0x14] + 0x2C ;  if (dst != src) *dst = *src ;  return dst;
//
// EAX = dst on both paths (full EAX compared). g_pSysInterface (0x006A8C64) is read once, before [this+0x14] (the original's order). ECX/EDX leave as scratch.
// Size 25 (0x00566800..0x00566818; capstone over the exe bytes, NOP filler follows the RET 4). Verified in the function lab (tests/lab/FUN_00566800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00566800(void* self, void* /*edx*/, uint32_t /*unused*/) {
    uint8_t* const src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    uint8_t* const dst = static_cast<uint8_t*>(h2::rdp(self, 0x14)) + 0x2C;
    if (dst != src) h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst));
}

} // namespace h2::impl
