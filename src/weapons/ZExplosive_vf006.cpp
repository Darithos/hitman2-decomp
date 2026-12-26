// ZExplosive vtable slot 6 -- 0x00504D70 -- load the explosive from a ZSaveGame stream: the ZGEOM base reader first, then the fields of the explosive (mirror of slot 5).
//
//   uint32_t __thiscall ZExplosive_vf006(ZExplosive* this, ZSaveGame* stream);       // RET 4; EAX = see below (a "bool" that is NOT a clean 0/1)
//
// r = 0x0043BC30(this, stream)                       (__thiscall, RET 4: the ZGEOM slot-6 reader; ends with `mov al,1`)
// if (AL(r) == 0) return r;                          (EAX = the callee's EAX unchanged, `pop edi; pop esi; ret 4`; the real callee always returns AL = 1, so this path is
//                                                     only reachable with a different callee)
// stream >> byte  this+0x18, +0x19, +0x1A            (0x0042BE20, operator>>(bool*): reads 1 byte into the address)
// stream >> dword this+0x1E, +0x22, +0x26, +0x32     (0x0042BDE0, operator>>(int*): reads 4 bytes; unaligned)
// stream >> dword slot                               (0x0042BDE0 with the address of the function's OWN STACK ARGUMENT SLOT (`lea ecx,[esp+0xc]`): the slot starts as the stream pointer
//                                                     (the value was kept in EDI) and is overwritten by the 4 bytes read; re-read at the end: `mov edx,[esp+0xc]`)
// stream >> dword this+0x54, +0x36, +0x2E, +0x2A     (0x0042BDE0)
// stream >> word  this+0x3E, +0x40                   (0x0042BDA0, operator>>(short*): reads 2 bytes)
// r2 = 0x00424330(sys98, slot);  this->0x3A = r2     (sys98 = [0x006A8C64]->0x98, read AFTER the loop; slot re-read after the last call; __thiscall, 1 stack arg)
// return (r2 & 0xFFFFFF00) | 1                       (`mov al,1` rewrites ONLY AL: bits 8..31 stay the result of 0x00424330 (`mov ecx,[ecx+4]; jmp 0x00428470`, which writes the whole of
//                                                     EAX on both its paths); NOT a clean bool, declared uint32_t)
//
// LOCALS (R2): the slot is ONE dword (the caller-pushed argument), the callee writes exactly 4 bytes into it.
// Callee EAX audit: 0x0043BC30 writes the whole of EAX (EAX loaded from the stack / the object) before its final `mov al,1` on every path; 0x0042BE20 / 0x0042BDE0 / 0x0042BDA0 end in
// `mov eax,esi` and their result is ignored; 0x00424330 writes the full EAX. No preload thunk is needed.
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked).
// Verified in the function lab (tests/lab/ZExplosive_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZExplosive_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));   // the original reuses the caller-pushed argument slot as the buffer
    const uint32_t r = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0x18);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0x19);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0x1A);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x1E);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x22);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x26);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x32);
    h2::callThis<uint32_t>(0x0042BDE0, stream, &slot);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x54);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x36);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x2E);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x2A);
    h2::callThis<uint32_t>(0x0042BDA0, stream, base + 0x3E);
    h2::callThis<uint32_t>(0x0042BDA0, stream, base + 0x40);
    const uint32_t ref = slot;                                                    // re-read after the calls, like `mov edx,[esp+0xc]`
    void* const helper = rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r2 = h2::callThis<uint32_t>(0x00424330, helper, ref);
    wr<uint32_t>(self, 0x3A, r2);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
