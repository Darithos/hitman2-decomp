// FUN_004d5cb0 -- 0x004D5CB0 -- hm2lights object method (slot 32 of the vtable 0x006533E8 that the constructor code stores into [this] at 0x004D5BFF): re-initialise from a record reader.
// Runs 0x004D5EF0 on this, skips one record entry with the dword at +0x72, reads the next record value from the reader and stores "is non-zero" as a byte at +0x76.
//
//   uint32_t __thiscall FUN_004d5cb0(void* this, uint32_t a1 /*unused*/, void* reader);   // RET 8; EAX = the result of the last call (0x005C1430), in full
//
//   0x004D5EF0(this);                                    // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead
//   0x005C10C0(reader, *(uint32_t*)(this+0x72));         // __thiscall, one stack argument (RET 4); result dead (EAX is overwritten by the next call)
//   r = 0x005C1430(reader);                              // __thiscall, no stack argument, plain RET; every path of it ends `mov eax,edx` (the whole of EAX)
//   *(uint8_t*)(this+0x76) = (r != 0);                   // `test eax,eax ; setnz cl ; mov [esi+0x76],cl`
//   return r;                                            // EAX untouched after the call (setnz writes CL)
//
// The first stack argument (`[esp+0xC]` at entry) is never read: the reader is the SECOND one (`mov edi,[esp+0x10]` after two pushes), matching RET 8. Callers: vtable slot only (no direct caller).
// Callee-EAX: 0x005C1430 writes all of EAX on its 4 return paths (all `mov eax,edx`), so a plain call keeps the result; 0x005C10C0's result is dead.
// Verified in the function lab (tests/lab/FUN_004d5cb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d5cb0(void* self, void* /*edx*/, uint32_t /*a1*/, void* reader) {
    h2::callThis<uint32_t>(0x004D5EF0, self);
    h2::callThis<uint32_t>(0x005C10C0, reader, h2::rd<uint32_t>(self, 0x72));
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint8_t>(self, 0x76, (r != 0u) ? 1u : 0u);
    return r;
}

} // namespace h2::impl
