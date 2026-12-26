// FUN_00594100 -- 0x00594100 -- (undercarriagecar.cpp) copy the 36-byte block at this+0xC to the destination in the first argument (0x005C2080, a `rep movsd` of 9 dwords), then copy the 12 bytes
// at this+0 into the buffer in the second argument. Returns the second argument.
//
//   void* __thiscall FUN_00594100(void* this, void* dst36, void* dst12);   // RET 8; EAX = dst12 (`mov eax,[esp+0xc]`, all of EAX)
//
//   0x005C2080(ECX = dst36, EDX = this+0xC);        // true register convention: ECX = destination, EDX = source, no stack argument, plain RET (`mov edi,ecx ; mov esi,edx ; mov ecx,9 ;
//                                                   // rep movsd`; ESI/EDI saved, EAX untouched: its result is not used here)
//   dst12[0] = [this];  dst12[1] = [this+4];  dst12[2] = [this+8];     // read after the call, in the order 0, 4, 8 (the loads and the stores interleave: dst12 may overlap this)
//   return dst12;
//
// Verified in the function lab (tests/lab/FUN_00594100.cpp), the callee mocked with logging of ECX and EDX and a scripted write of the 36 bytes. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00594100(void* self, void* /*edx*/, void* dst36, void* dst12) {
    const uintptr_t src = reinterpret_cast<uintptr_t>(self) + 0xC;
    reinterpret_cast<void(__fastcall*)(void*, void*)>(h2::resolveCall(0x005C2080))(dst36, reinterpret_cast<void*>(src));
    const uint32_t a = h2::rd<uint32_t>(self, 0);
    h2::wr<uint32_t>(dst12, 0, a);
    const uint32_t b = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(dst12, 4, b);
    const uint32_t c = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(dst12, 8, c);
    return dst12;
}

} // namespace h2::impl
