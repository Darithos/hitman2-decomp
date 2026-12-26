// FUN_0044d380 -- 0x0044D380 -- pop one entry of a ring buffer through 0x0044D300, store its byte, clear its slot and advance the (wrapped) write index at this+0x38.
//
//   uint32_t __thiscall FUN_0044d380(void* this);        // plain RET, no stack argument; EAX = the result of 0x0044D300
//
//   r = callThis(0x0044D300, this);                       // thiscall, no stack args; writes the full EAX on every path (checked in its asm)
//   byte [ [this+0x44] + [this+0x38] ] = (uint8_t) r;
//   i = [this+0x38] (RE-READ);  p = [this+0x50];  [this+0x38] = i + 1;  [p + r*4] = 0;      // the whole of r is the table index
//   [this+0x38] = [this+0x38] & ([this+0x1C] - 1);        // the field is re-read after the two stores above (the mask is applied to memory, not to the register copy)
//   return r;
// Convention: ECX is saved in ESI, no stack argument, plain RET: __thiscall (caller 0x0044CF4C in FUN_0044C2A0: `mov ecx,[esp+0xC8] ; call 0x44d380`, EAX used as r afterwards).
// EAX AT THE RET: EAX is only written by the call (everything after uses ECX/EDX): the callee's result; 0x0044D300 ends `mov eax,[ecx]` / `mov eax,edi` / `mov eax,[esi+0x34]`: all of EAX is written.
// Verified in the function lab (tests/lab/FUN_0044d380.cpp), 0x0044D300 mocked (thiscall, returns a controlled small value because the original uses it as a dword index); includes
// cases where the byte store and the dword store alias [this+0x38] / [this+0x1C], so the re-reads show. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0044d380(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x0044D300, self);
    {
        const uint32_t idx = h2::rd<uint32_t>(self, 0x38);
        void* const buf = h2::rdp(self, 0x44);
        h2::wr<uint8_t>(buf, idx, static_cast<uint8_t>(r));
    }
    {
        const uint32_t idx = h2::rd<uint32_t>(self, 0x38);
        void* const tab = h2::rdp(self, 0x50);
        h2::wr<uint32_t>(self, 0x38, idx + 1u);
        h2::wr<uint32_t>(tab, 4u * r, 0u);
    }
    {
        const uint32_t mask = h2::rd<uint32_t>(self, 0x1C) - 1u;
        const uint32_t cur = h2::rd<uint32_t>(self, 0x38);
        h2::wr<uint32_t>(self, 0x38, cur & mask);
    }
    return r;
}

} // namespace h2::impl
