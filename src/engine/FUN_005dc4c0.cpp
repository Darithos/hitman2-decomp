// FUN_005dc4c0 -- 0x005DC4C0 -- integer multiply-assign for the script value cell: [this] = [this] * *a1 (low 32 bits); returns a1.
//
//   uint32_t __thiscall FUN_005dc4c0(void* this, const int32_t* a1);   // RET 4; caller 0x005DB5F7 (`mov ecx,eax ; call`)
//
//   edx = *a1 ; edx *= [this] ; [this] = edx ;                       // `mov edx,[eax] ; imul edx,[ecx] ; mov [ecx],edx` : *a1 is read before [this]; the store comes last
//   return a1 ;                                                      // EAX = the argument pointer (`mov eax,[esp+4]`, never changed)
//
// The type tag at +4 is not checked or changed. Verified in the function lab (tests/lab/FUN_005dc4c0.cpp, including a1 == this). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dc4c0(void* self, void* /*edx*/, uint32_t a1) {
    const void* const p = reinterpret_cast<const void*>(static_cast<uintptr_t>(a1));
    const uint32_t x = h2::rd<uint32_t>(p, 0);
    const uint32_t y = h2::rd<uint32_t>(self, 0);
    h2::wr<uint32_t>(self, 0, x * y);
    return a1;
}

} // namespace h2::impl
