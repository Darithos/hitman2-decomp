// FUN_00408390 -- 0x00408390 -- actions.cpp: refresh the per-action state bytes of the input buffer: for every action id of the table at 0x00681778, copy the sign of the system interface's state byte into the buffer
// (0x7F when set, else 0) and clear the one-shot bit 6 (re-writing 0x7F for it).
//
//   uint32_t __thiscall FUN_00408390(void* this);   // plain RET, no stack argument; EAX = 0 on every path (the loop counter reaches 0 / [S+0xC] is 0)
//
//   S = 0x00409150(0x00681778);  buf = [S]; n = [S+0xC];               // __stdcall (RET 4), one argument = the ADDRESS of a global table descriptor
//   for (i = 0; i < n; ++i, ++buf) {
//       id = this->vf32([[S+8] + i*12 + 4]);                           // call [vt+0x80], one stack argument -> an action id
//       st = &g_pSysInterface[id*5 + 0xD08];                           // byte state at sys + 0xD08 + 5*id; [0x006A8C64] is re-loaded before each use
//       buf[ [this+0x1324] ] = (int8_t)*st < 0 ? 0x7F : 0;
//       if (*st & 0x40) { buf[ [this+0x1324] ] = 0x7F;  *st &= 0xBF; }
//   }
//   return 0;                                                           // EAX = the decremented counter (0) or the tested [S+0xC] (0)
//
// Global 0x006A8C64 (g_pSysInterface, pointer; read 2 or 3 times per record exactly as the original), 0x00681778 is passed by ADDRESS (a descriptor in .data). Convention: __thiscall (ECX = this is read first:
// `mov esi,ecx`), no stack argument, plain RET. Slot 32 belongs to this (receiver class not identified).
// Verified in the function lab (tests/lab/FUN_00408390.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00408390(void* self, void* /*edx*/) {
    void* const S = h2::callStd<void*>(0x00409150, h2::gaddr(0x00681778));
    uint32_t n = h2::rd<uint32_t>(S, 0xC);
    uint8_t* buf = static_cast<uint8_t*>(h2::rdp(S, 0));
    if (n == 0u) return 0u;
    uint32_t off = 0;
    do {
        const uint32_t arg = h2::rd<uint32_t>(h2::rdp(S, 8), off + 4u);
        const uint32_t id5 = h2::vcall<uint32_t>(self, 32, arg) * 5u;
        const uint8_t st = h2::rd<uint8_t>(h2::gp(0x006A8C64), id5 + 0xD08u);
        if ((st & 0x80u) != 0u) buf[h2::rd<uint32_t>(self, 0x1324)] = 0x7F;
        else buf[h2::rd<uint32_t>(self, 0x1324)] = 0x00;
        if ((h2::rd<uint8_t>(h2::gp(0x006A8C64), id5 + 0xD08u) & 0x40u) != 0u) {
            buf[h2::rd<uint32_t>(self, 0x1324)] = 0x7F;
            void* const sys = h2::gp(0x006A8C64);                    // `mov ecx,[0x006A8C64] ; and byte [eax+ecx+0xD08],0xBF`: one more load of the global, one read-modify-write
            h2::wr<uint8_t>(sys, id5 + 0xD08u, static_cast<uint8_t>(h2::rd<uint8_t>(sys, id5 + 0xD08u) & 0xBFu));
        }
        ++buf;
        off += 0xCu;
        --n;
    } while (n != 0u);
    return 0u;
}

} // namespace h2::impl
