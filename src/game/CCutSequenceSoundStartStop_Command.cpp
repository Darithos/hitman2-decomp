// CCutSequenceSoundStartStop_Command -- 0x004953C0 -- CCutSequenceSoundStartStop::Command (cutsequence.cpp): when the command id (low word of a1) equals the stored word at this+0x13F and the
// byte flag this+0xAE is set, release the sound object referenced by the dword at this+0xB7 (look it up with 0x004242C0, destroy it with 0x00454440 + operator delete 0x00454420), clear the
// reference, call virtual 40 (no argument) and virtual 23 (0x10, 0) of `this`.
//
//   uint32_t __thiscall CCutSequenceSoundStartStop_Command(void* this, uint32_t a1, uint32_t a2);   // RET 8 (a2 unused); EAX = 0 on every path (`xor eax,eax` before the ret) -- thiscall, unnamed
//   caller: vtable slot only (the class' Command slot); PS2 twin 0x0027B110 has the same shape (unregister + virtual calls)
//
//   if ((uint16)a1 != *(uint16*)(this+0x13F) || *(uint8*)(this+0xAE) == 0) return 0;
//   ref = *(uint32*)(this+0xB7);                              // unaligned dword
//   engine = *(void**)(g_pSysInterface + 0x98);               // g_pSysInterface 0x006A8C64 read once, AFTER the ref
//   obj = 0x004242C0(engine, ref)                             // __thiscall (it reloads ECX itself), RET 4
//   if (obj) { 0x00454440(obj); 0x00454420(obj); }            // ~ZSoundObject (__thiscall, plain RET), operator delete (cdecl: `add esp,4` after the call)
//   *(uint32*)(this+0xB7) = 0;
//   this.vf40();                                              // call [vt+0xA0], no stack argument (vtable of `this`, receiver class family not identified; not in the mixed-pop list)
//   this.vf23(0x10, 0);                                       // call [vt+0x5C], two stack arguments (pushed 0 then 0x10)
//   return 0;
//
// Verified in the function lab (tests/lab/CCutSequenceSoundStartStop_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceSoundStartStop_Command(void* self, void* /*edx*/, uint32_t a1, uint32_t /*a2*/) {
    if (static_cast<uint16_t>(a1) != h2::rd<uint16_t>(self, 0x13F)) return 0u;
    if (h2::rd<uint8_t>(self, 0xAE) == 0) return 0u;
    const uint32_t ref = h2::rd<uint32_t>(self, 0xB7);
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    void* const obj = h2::callThis<void*>(0x004242C0, engine, ref);
    if (obj != nullptr) {
        h2::callThis<uint32_t>(0x00454440, obj);
        h2::callCdecl<uint32_t>(0x00454420, obj);
    }
    h2::wr<uint32_t>(self, 0xB7, 0u);
    h2::vcall<uint32_t>(self, 40);
    h2::vcall<uint32_t>(self, 23, 0x10u, 0u);
    return 0u;
}

} // namespace h2::impl
