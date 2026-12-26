// FUN_0040bcf0 -- 0x0040BCF0 -- (actions.cpp, a guess from the tracked row before it) inline-style constructor of a 10-byte array element: clear the dword at this+4
// and the byte at this+8 (this+0 and this+9 untouched), return this. Referenced only by `push 0x0040BCF0` at 0x004078B7: the constructor argument of the CRT's
// `eh vector constructor iterator` 0x005A1577 (ptr = new block + 4, element size 0x0A, count EDI, dtor 0x00404C80), which calls it as `mov ecx,esi ; call [ebp+0x14]`.
//
//   void* __thiscall FUN_0040bcf0(void* this);  // plain RET, no stack argument; EAX = this (`mov eax,ecx` first: all of EAX); ECX is left 0 (volatile, not a result)
//
//   this->f4 = 0;  this->b8 = 0;  return this;
//
// Size 11 = mov eax,ecx (2) + xor ecx,ecx (2) + mov [eax+4],ecx (3) + mov [eax+8],cl (3) + ret (1), checked with capstone over the exe bytes; 0x90 padding follows.
// Verified in the function lab (tests/lab/FUN_0040bcf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0040bcf0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint8_t>(self, 8, 0u);
    return self;
}

} // namespace h2::impl
