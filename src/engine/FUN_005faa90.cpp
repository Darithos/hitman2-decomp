// FUN_005faa90 -- 0x005FAA90 -- enginedatabase.cpp: constructor of a small packed object (fields at odd offsets): stores the vtable 0x00662264 into [this],
// zeroes the dwords +0x27 / +0x2F / +0x33 / +0x3B / +0x3F and the bytes +0x47 / +0x48 / +0x49, sets the dword +0x2B to 2, and stores into +0x43 a 0x40000-byte
// block from the allocator 0x005D4FD0 (operator new: the global allocator object's slot 1 or the CRT malloc; cdecl, one stack argument, `add esp,4` here).
// Referenced by the immediate at 0x005FAE76 (no other reference in the census).
//
//   void* __thiscall FUN_005faa90(void* this);       // plain RET, no stack argument; EAX = this (`mov eax,esi`, all 32 bits)
//
// The stores keep the original's order (none overlap). 0x005D4FD0 ignores ECX (it overwrites it on one path and tail-jumps to the CRT malloc 0x005A0D7B,
// cdecl, on the other), so the C++ call need not hand it `this`. Convention from the bytes: ECX read first (`mov esi,ecx`), plain RET, no stack read.
// No global, no SEH frame, no x87. Verified in the function lab (tests/lab/FUN_005faa90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005faa90(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0x00662264u);           // vtable
    h2::wr<uint32_t>(self, 0x3F, 0u);
    h2::wr<uint8_t>(self, 0x48, 0u);
    h2::wr<uint32_t>(self, 0x33, 0u);
    h2::wr<uint8_t>(self, 0x47, 0u);
    h2::wr<uint8_t>(self, 0x49, 0u);
    h2::wr<uint32_t>(self, 0x3B, 0u);
    h2::wr<uint32_t>(self, 0x2B, 2u);
    h2::wr<uint32_t>(self, 0x2F, 0u);
    h2::wr<uint32_t>(self, 0x27, 0u);
    h2::wr<uint32_t>(self, 0x43, h2::callCdecl<uint32_t>(0x005D4FD0, 0x40000u));
    return self;
}

} // namespace h2::impl
