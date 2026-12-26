// ZPackedDataChunk_dtor_ZPackedDataChunk -- 0x005B6B20 -- iozip.cpp: ~ZPackedDataChunk: release the data block of a chunk unless the chunk does not own it, then clear four fields.
//
//   uint32_t __thiscall ZPackedDataChunk_dtor_ZPackedDataChunk(void* this);        // plain RET, no stack argument; EAX described below (callers ignore it as a destructor, kept exact anyway)
//
//   p = [this+1] ;                                       // an UNALIGNED dword (packed struct): byte [this] is the "borrowed" flag at +0
//   if (p == 0) return 0 ;                               // EAX = p = 0, nothing is cleared
//   if (byte [this] == 0) {                              // the chunk owns its block
//       a = [[0x006643CC]] ;                             // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58
//       if (a != 0) EAX = a->vf3(p) ;                    // `mov edx,[ecx] ; push eax ; call [edx+0xC]`: ONE stack argument, ECX = a, EAX = p at the call (callee-EAX rule: a naked preload thunk)
//       else        EAX = 0x005A0D12(p) ;                // CRT free, __cdecl, `push eax ; call ; add esp,4`; its EAX (junk of a void function) stays in EAX
//   } else EAX = p ;                                     // flag set: the block is not freed
//   [this+1] = [this+5] = [this+9] = [this+0x11] = 0 ;   // four dword stores that do not touch EAX
//   return EAX ;
// EAX at the ret is the vcall / free result or p, in full: the return value is kept in a local across the clearing stores (the original's EAX stays untouched by them).
// Globals: 0x006A8C58 (read, a pointer, declared in the lab test). Verified in the function lab (tests/lab/ZPackedDataChunk_dtor_ZPackedDataChunk.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ecx = a ; eax = p ; edx = [ecx] ; push p ; call [edx+0xC]   -- allocator slot 3 (an original __thiscall callee with ONE stack argument: RET 4), entered with the original's EAX = p
__declspec(naked) uint32_t __stdcall ZPDC_dtor_Call3(void* /*a*/, uint32_t /*p*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZPackedDataChunk_dtor_ZPackedDataChunk(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 1);
    if (p == 0) return 0u;
    uint32_t r = p;
    if (h2::rd<uint8_t>(self, 0) == 0) {
        void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (a) r = ZPDC_dtor_Call3(a, p);
        else r = h2::callCdecl<uint32_t>(0x005A0D12, p);
    }
    h2::wr<uint32_t>(self, 1, 0u);
    h2::wr<uint32_t>(self, 5, 0u);
    h2::wr<uint32_t>(self, 9, 0u);
    h2::wr<uint32_t>(self, 0x11, 0u);
    return r;
}

} // namespace h2::impl
