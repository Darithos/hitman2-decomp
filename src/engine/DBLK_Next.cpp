// DBLK_Next -- 0x005BFA50 -- dblk.cpp: advance the record cursor this+8 past the current record (opcode byte + operands, the operand size depends on the opcode).
//
//   uint32_t __thiscall DBLK_Next(DBLK* this);    // plain RET, no stack argument; EAX = the jump-table index / opcode-1 the switch left (see below), NOT a status
//
//   p = this->8;  op = *(uint8_t*)p;  if (op != 0xFF) op &= 0x3F;
//   eax = op - 1;                                         (DEC EAX on the zero-extended byte: op == 0 gives 0xFFFFFFFF)
//   if (eax > 11) { next = p + 1;  /* default: `xor ecx,ecx; lea ecx,[edx+ecx+1]` */ }   // EAX stays op - 1
//   else switch (idx = byte [0x005BFAD8 + eax]) {          // idx table 00 01 01 02 02 04 03 01 03 01 01 03; jump table 0x005BFAC4 = { 0x5BFA85, 0x5BFA93, 0x5BFAA1, 0x5BFA79, 0x5BFAB8 }
//       idx 0: next = p + 8 + 1;               idx 1: next = p + 4 + 1;
//       idx 2: next = p + strlen(p + 1) + 1 + 1;  (`repne scasb`, EAX = 0 from `xor eax,eax`: the function returns 0 there)
//       idx 3: next = p + [p+1] + 1;           idx 4: next = p + 1 (the default code);
//   }   EAX = idx on every table path except idx 2 (0).
//   this->8 = next;  return eax;
//
// The two tables are .rdata (read with h2::g, not declared). The jump `jmp [eax*4+0x5BFAC4]` is a switch over the five targets of that table, written as a C++ switch (not a computed tail jump).
// Verified in the function lab (tests/lab/DBLK_Next.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall DBLK_Next(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x08);
    const uint8_t* const pb = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p));
    uint8_t op = pb[0];
    if (op != 0xFFu) op = static_cast<uint8_t>(op & 0x3Fu);
    uint32_t eax = static_cast<uint32_t>(op) - 1u;
    uint32_t next;
    if (eax > 0xBu) {
        next = p + 1u;
    } else {
        const uint32_t idx = h2::g<uint8_t>(0x005BFAD8u + eax);
        eax = idx;
        switch (h2::g<uint32_t>(0x005BFAC4u + 4u * idx)) {
            case 0x005BFA79u: next = p + h2::rd<uint32_t>(pb, 1) + 1u; break;
            case 0x005BFA85u: next = p + 8u + 1u; break;
            case 0x005BFA93u: next = p + 4u + 1u; break;
            case 0x005BFAA1u: {
                uint32_t n = 0u;
                while (pb[1u + n] != 0u) ++n;
                next = p + (n + 1u) + 1u;
                eax = 0u;
                break;
            }
            default: next = p + 1u; break;   // 0x005BFAB8
        }
    }
    h2::wr<uint32_t>(self, 0x08, next);
    return eax;
}

} // namespace h2::impl
