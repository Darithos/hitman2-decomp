// FUN_0053e570 -- 0x0053E570 -- infodisplay.cpp (module guess): a virtual method (the dword 0x0065AE34 of the tables 0x0065ACA0 / 0x0065AD60; no direct caller):
// store the low byte of the argument at +0x95 of each of the 16 objects whose pointers sit in 4 groups of 4 at this+0x7E + 0x18*i (+0, +4, +8, +0xC).
//
//   uint32_t __thiscall FUN_0053e570(void* this, uint8_t v);    // RET 4; ECX read first (`lea eax,[ecx+0x86]`)
//
//   p = this + 0x86;  for 4 times { [p-8]->0x95 = v; [p]->0x95 = v; [p-4]->0x95 = v; [p+4]->0x95 = v; p += 0x18; }   // this order; each pointer read
//   return p;                                                                                                       // just before its store
//
// EAX: this + 0x86 + 4 * 0x18 = this + 0xE6 (the advanced pointer, all of EAX). Only the low byte of the argument slot is read (`mov cl,[esp+4]`).
// Verified in the function lab (tests/lab/FUN_0053e570.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0053e570(void* self, void* /*edx*/, uint32_t v) {
    const uint8_t b = static_cast<uint8_t>(v);
    uint8_t* p = static_cast<uint8_t*>(self) + 0x86;
    for (int n = 4; n != 0; --n) {
        h2::wr<uint8_t>(h2::rdp(p - 8, 0), 0x95, b);
        h2::wr<uint8_t>(h2::rdp(p, 0), 0x95, b);
        h2::wr<uint8_t>(h2::rdp(p - 4, 0), 0x95, b);
        h2::wr<uint8_t>(h2::rdp(p + 4, 0), 0x95, b);
        p += 0x18;
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
