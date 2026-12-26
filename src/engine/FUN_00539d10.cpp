// FUN_00539d10 -- 0x00539D10 (guimain.cpp; direct caller FUN_00538D80 at 0x00538DFB) -- find a geometry reference with the lookup 0x00539C70, convert it to an object with the engine database
// (g_pSysInterface->0x98) and return the reference only when that object is derived from class id 0x001007D2; otherwise 0.
//
//   uint32_t __thiscall FUN_00539d10(void* this);          // plain RET, no stack argument; EAX = the lookup's result or 0 (all of EAX)
//
//   r = 0x00539C70(this);                                  // __thiscall (ECX = this untouched), no stack argument (plain RET); the result is kept in ESI
//   if (r == 0) return 0;
//   obj = 0x00424330(engine = [0x006A8C64]->0x98, r);       // GeomRefToPtr: __thiscall, 1 stack argument (RET 4); its result is dereferenced (`mov edx,[eax]`)
//   if (!(obj->vf115(0x001007D2) & 0xFF)) return 0;        // vtable +0x1CC, __thiscall, 1 stack argument (RET 4: IsDerivedFrom-style, result tested in AL only)
//   return r;                                               // `mov eax,esi`
//
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read unchecked once, after the lookup). Callee-EAX: 0x00539C70 writes EAX at its first instruction and every exit
// (`xor eax,eax` or the result of 0x00424310, which reaches 0x004283E0), so nothing of the caller's EAX survives; 0x00424330 is `mov ecx,[ecx+4] ; jmp 0x00428470`, which writes
// the full EAX on both paths; the virtual call's result is only tested in AL.
// Verified in the function lab (tests/lab/FUN_00539d10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00539d10(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x00539C70, self);
    if (r == 0u) return 0u;
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const obj = h2::callThis<const void*>(0x00424330, engine, r);
    if ((h2::vcall<uint32_t>(obj, 115, 0x001007D2u) & 0xFFu) == 0u) return 0u;
    return r;
}

} // namespace h2::impl
