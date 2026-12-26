// ZGeomBuffer_AllocBaseGeom -- 0x00427F30 -- geombuffer.cpp: allocate a 0x70-byte geometry record in the buffer and initialise it.
//
//   uint32_t __thiscall ZGeomBuffer_AllocBaseGeom(void* this);   // plain RET, no stack argument; ECX read; EAX = the record pointer (0x004285D0's result, `mov eax,edi`)
//                                                                // ENTRY-EAX FUNCTION: the first call pushes EAX after `setnz al`, i.e. (entryEax & 0xFFFFFF00) | (this[+0x24] != 0) as a stack argument
//
//   flag = ([this+0x24] != 0) ; arg = (entryEax & ~0xFF) | flag ;                            // `setnz al ; push eax`
//   off = 0x004285F0([this+0x14], 0x70, arg) ;                                              // __thiscall, RET 8; -1 = out of room
//   if (off == -1) 0x00429000(this) ;                                                       // __thiscall, plain RET, result unused (`off` stays -1)
//   rec = 0x004285D0([this+0x14], off) ;                                                    // __thiscall, RET 4: [ecx+4] + off
//   if ([this+0x20] < off + 0x70) [this+0x20] = off + 0x70 ;                                // unsigned `jnc`
//   0x00429600(rec) ;                                                                       // __thiscall, plain RET
//   if ([this+0x24]) [rec+0x3C] |= 0x100000 ; else 0x005BBFA0(rec, 0x8000000, 0) ;          // RET 8 (args pushed 0, then 0x8000000)
//   [0x006A8C58]->vf18(rec, 0x70, 0xAF00AF) ;                                               // slot 18 (offset 0x48), 3 arguments; the global holds an object pointer; result unused
//   return rec ;
//
// receiver unknown slot 18 (the object held by 0x006A8C58; wide-list mixed-pop set [0,1,2,3,4,5,7]); mocked with the 3 pushed arguments. All callee RETs read from their asm (calls.txt).
// Verified in the function lab (tests/lab/ZGeomBuffer_AllocBaseGeom.cpp; the original through lab::EaxThunk with a random entry EAX). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZGeomBuffer_AllocBaseGeom(void* self, uint32_t entryEax) {
    const uint32_t flag = h2::rd<uint32_t>(self, 0x24) != 0u ? 1u : 0u;
    const uint32_t arg = (entryEax & 0xFFFFFF00u) | flag;
    const uint32_t off = h2::callThis<uint32_t>(0x004285F0, h2::rdp(self, 0x14), 0x70u, arg);
    if (off == 0xFFFFFFFFu) h2::callThis<uint32_t>(0x00429000, self);
    const uint32_t rec = h2::callThis<uint32_t>(0x004285D0, h2::rdp(self, 0x14), off);
    const uint32_t top = off + 0x70u;
    if (h2::rd<uint32_t>(self, 0x20) < top) h2::wr<uint32_t>(self, 0x20, top);
    void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(rec));
    h2::callThis<uint32_t>(0x00429600, r);
    if (h2::rd<uint32_t>(self, 0x24) != 0u) h2::wr<uint32_t>(r, 0x3C, h2::rd<uint32_t>(r, 0x3C) | 0x100000u);
    else h2::callThis<uint32_t>(0x005BBFA0, r, 0x8000000u, 0u);
    h2::vcall<uint32_t>(h2::gp(0x006A8C58), 18, rec, 0x70u, 0x00AF00AFu);
    return rec;
}

} // namespace h2::impl
