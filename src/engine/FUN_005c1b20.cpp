// FUN_005c1b20 -- 0x005C1B20 -- dbread.cpp: initialise a table object: store sizes / flags, allocate b*2 bytes and fill it with the 16-bit words 0, 1, 2, ... b-1.
//
//   uint32_t __thiscall FUN_005c1b20(DBREAD* this, int a, int b, uint32_t c, int d);    // RET 0x10; EAX = the allocator's result (the buffer pointer), in full
//
//   this->8 = b;  this->0x10 = 0;  this->0xC = ((d - a) & (d - 1)) + a;  this->0 = c;
//   n = b + b;   alloc = *(*(0x006643CC)) (0x006643CC = .rdata constant 0x006A8C58 = g_pAlloc, the allocator-pointer global; read AFTER the four stores);
//   p = alloc != 0 ? alloc->vf1(n)                       (`call [vtable+4]`, one stack argument, RET 4; EAX = n when the call leaves it: preloaded thunk)
//                  : 0x005A0D7B(n & 0x1FFFFFFF);         (__cdecl, one stack argument, `add esp,4`)
//   this->4 = p;  this->0x14 (byte) = 0;
//   for (i = 0; i < this->8 (signed, re-read every pass; also tested once before the loop); i++) *(uint16_t*)(p + 2*i) = (uint16_t)i;       (`mov word ptr [eax+ecx*2],cx`)
//   return p;
//
// Callee-EAX: the virtual call's result stays in EAX through the whole function. The call goes through a naked thunk that enters the callee with EAX = n (the original's EAX at the call: `add eax,eax`)
// and the lab mock is a naked pass-through that sometimes returns that entry EAX (driven only when the loop does not run, since the loop would write through it). 0x005A0D7B (malloc wrapper) writes EAX
// on its only path. The stack arguments of 0x10 bytes: a (EDX at entry [esp+4]), b ([esp+8]), c, d.
// Allocator slot 1 pops 1 argument (RET 4) for the allocator class (receiver = g_pAlloc object, as in the other release/alloc sites).
// Verified in the function lab (tests/lab/FUN_005c1b20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = allocator object, EAX = eaxIn (the original's EAX at the call), one stack argument: mov edx,[ecx] ; push n ; call [edx+4]
__declspec(naked) uint32_t __stdcall FUN_005c1b20_AllocEax(uint32_t /*alloc*/, uint32_t /*eaxIn*/, uint32_t /*n*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005c1b20(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    const uint32_t m = ((d - a) & (d - 1u)) + a;
    h2::wr<uint32_t>(self, 0x08, b);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x0C, m);
    h2::wr<uint32_t>(self, 0x00, c);
    const uint32_t alloc = h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC));
    uint32_t n = b + b;
    uint32_t p;
    if (alloc != 0u) {
        p = FUN_005c1b20_AllocEax(alloc, n, n);
    } else {
        n &= 0x1FFFFFFFu;
        p = h2::callCdecl<uint32_t>(0x005A0D7B, n);
    }
    const int32_t cnt = static_cast<int32_t>(h2::rd<uint32_t>(self, 0x08));
    h2::wr<uint32_t>(self, 0x04, p);
    h2::wr<uint8_t>(self, 0x14, 0u);
    if (cnt > 0) {
        uint32_t i = 0u;
        do {
            h2::wr<uint16_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 2u * i, static_cast<uint16_t>(i));
            ++i;
        } while (static_cast<int32_t>(i) < static_cast<int32_t>(h2::rd<uint32_t>(self, 0x08)));
    }
    return p;
}

} // namespace h2::impl
