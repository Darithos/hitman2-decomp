// FUN_0049fa70 -- 0x0049FA70 -- pointeroptions.cpp: when the enabled byte at this+0x90 is set, look up the scene object named by the string at 0x00684994 and tell its geom about the
// message id registered in the word this+0x8E (virtual slot 70 of the geom). The stack argument (RET 4) is never read.
//
//   uint32_t __thiscall FUN_0049fa70(void* this, uint32_t unused);      // RET 4; EAX = 0 or 1 in full on every path
//
//   if (byte[this+0x90] == 0) return 0;                        // `xor eax,eax`
//   E = [g_pSysInterface+0x98];  scene = 0x00422270(E);        // `lea eax,[ecx+0x1C4B]`, thiscall, RET 0
//   id = 0;  scene.vf34(0x00684994, &id);                      // slot 34 (+0x88), two stack args popped by the callee (RET 8); `id` is the 4-byte local of the leading `push ecx`
//   if (id == 0) return 0;                                     // EAX = the loaded local (0)
//   geom = 0x00424330([g_pSysInterface+0x98] (re-read), id);   // GeomRefToPtr, thiscall, RET 4
//   if (geom == 0) return 0;                                   // EAX = geom = 0
//   geom->vf70(zero-extended word[this+0x8E], dword[this+0x7A], 0);   // call [edx+0x118]: ZGEOM slot 70 = 0x0043E4A0 RET 0xC in every ZGEOM vtable (3 args); result ignored
//   return 1;                                                  // `mov eax,1`
//
// Receiver of slot 34: the embedded scene object (class unidentified; the same call is verified in FUN_00567870): `receiver unknown slot 34`. All results are constants (EAX is overwritten
// by `xor eax,eax` / `mov eax,1` or is the zero that was tested), so the callee-EAX rule does not apply.
// Verified in the function lab (tests/lab/FUN_0049fa70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049fa70(void* self, void* /*edx*/, uint32_t /*unused*/) {
    if (h2::rd<uint8_t>(self, 0x90) == 0) return 0u;
    void* const engine0 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t scene = h2::callThis<uint32_t>(0x00422270, engine0);
    uint32_t id = 0;
    h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(scene)), 34, 0x00684994u, reinterpret_cast<uint32_t>(&id));
    if (id == 0) return 0u;
    const uint32_t geom = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), id);
    if (geom == 0) return 0u;
    h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(geom)), 70, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x8E)), h2::rd<uint32_t>(self, 0x7A), 0u);
    return 1u;
}

} // namespace h2::impl
