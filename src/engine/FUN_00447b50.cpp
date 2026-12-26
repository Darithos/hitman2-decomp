// FUN_00447b50 -- 0x00447B50 -- constructor-style initialiser of a zparticle.cpp record (a node of a global doubly linked list): fills the record from 13 stack arguments and appends it at the head
// of the list headed by the globals 0x006A8C70 (newest record) / 0x006A8C6C (oldest record).
//
//   uint32_t __thiscall FUN_00447b50(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, ... uint32_t a12);     // RET 0x34 (13 stack arguments); EAX = this
//
//   [+0]=a0; [+4]=1; [+0xC]=0; [+0x10]=0; [+0x14]=0; [+0x18]=a1; byte[+0x1C]=0;
//   prev = [0x006A8C70];  word[+0x1D] = prev ? (uint16)(word[prev+0x1D] + 1) : 0;
//   [+0x10] = [0x006A8C70] (re-read);  [+0x14] = 0;
//   prev = [0x006A8C70] (re-read);  if (prev) [prev+0x14] = this; else [0x006A8C6C] = this;
//   [0x006A8C70] = this;
//   [+0x1F]=a3; [+0x23]=a4; [+0x27]=a5; [+0x2B]=a6; [+0x2F]=a7; [+0x33]=a8; [+0x37]=a9; [+0x3B]=a10; [+0x3F]=0; [+0x43]=0; [+0x47]=a12;      // a2 and a11 are never read
//
// The record is packed (the dword stores at +0x1F .. +0x47 are unaligned): everything goes through h2::rd / h2::wr. EAX = this (`mov eax,ecx` at the entry, never overwritten).
// Globals: 0x006A8C70 (a pointer to the previous head record, read three times and written once) and 0x006A8C6C (written only when the list was empty), through h2::g / gset / gp.
// Convention from the asm: `mov eax,ecx` then stores through EAX: thiscall; `RET 0x34`.
// Size 175. Verified in the function lab (tests/lab/FUN_00447b50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_00447b50(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t /*a2*/, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8,
                              uint32_t a9, uint32_t a10, uint32_t /*a11*/, uint32_t a12) {
    h2::wr<uint32_t>(self, 0x00, a0);
    h2::wr<uint32_t>(self, 0x04, 1u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x18, a1);
    h2::wr<uint8_t>(self, 0x1C, 0u);
    void* prev = h2::gp(0x006A8C70);
    if (prev != nullptr) {
        const uint16_t w = h2::rd<uint16_t>(prev, 0x1D);
        h2::wr<uint16_t>(self, 0x1D, static_cast<uint16_t>(w + 1u));
    } else {
        h2::wr<uint16_t>(self, 0x1D, 0u);
    }
    h2::wr<uint32_t>(self, 0x10, h2::g<uint32_t>(0x006A8C70));
    h2::wr<uint32_t>(self, 0x14, 0u);
    prev = h2::gp(0x006A8C70);
    if (prev != nullptr) h2::wr<uint32_t>(prev, 0x14, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    else h2::gset<uint32_t>(0x006A8C6C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::gset<uint32_t>(0x006A8C70, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::wr<uint32_t>(self, 0x1F, a3);
    h2::wr<uint32_t>(self, 0x23, a4);
    h2::wr<uint32_t>(self, 0x27, a5);
    h2::wr<uint32_t>(self, 0x2B, a6);
    h2::wr<uint32_t>(self, 0x2F, a7);
    h2::wr<uint32_t>(self, 0x33, a8);
    h2::wr<uint32_t>(self, 0x37, a9);
    h2::wr<uint32_t>(self, 0x3B, a10);
    h2::wr<uint32_t>(self, 0x3F, 0u);
    h2::wr<uint32_t>(self, 0x43, 0u);
    h2::wr<uint32_t>(self, 0x47, a12);
    return self;
}

} // namespace h2::impl
