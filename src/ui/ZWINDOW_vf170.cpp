// ZWINDOW vtable slot 170 -- 0x004C4220 -- convert the geometry reference at this+0x64 into an object pointer; with no reference first ask the scene COM object for the default one.
//
//   uint32_t __thiscall ZWINDOW_vf170(ZWINDOW* this);                                       // plain RET; EAX = the result of 0x00424330
//
// ref = this->0x64;
// if (!ref) { com = 0x00422270([g_pSysInterface]->0x98 /*ECX*/);           // GetSceneCom: `lea eax,[ecx+0x1C4B]; ret`, runs for real in the lab (no mock needed)
//             local = 0;  com.vf34(0x0068AD68 /*gaddr*/, &local);           // vtable +0x88 (unaligned object at engine+0x1C4B), 2 stack args (RET 8); fills `local`
//             ref = local; }                                                // [esp] is the one 4-byte stack slot of the original (`push ecx`)
// return 0x00424330([g_pSysInterface]->0x98 /*ECX*/, ref);                  // the global is read again for every call; EAX = the full-EAX result
// Callee-EAX: 0x00424330 = `mov ecx,[ecx+4]; jmp 0x00428470`: writes the full EAX on both paths (0, or [eax+0x54]); returned as is. The vf34 result is overwritten (not used).
// R2: the original's frame for this function is a single dword (`push ecx`), `local` is that dword. Global read: 0x006A8C64 (pointer, read 2 or 3 times).
// Verified in the function lab (tests/lab/ZWINDOW_vf170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOW_vf170(void* self, void* /*edx*/) {
    uint32_t ref = h2::rd<uint32_t>(self, 0x64);
    if (ref != 0) {
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        return h2::callThis<uint32_t>(0x00424330, eng, ref);
    }
    void* const eng0 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const com = h2::callThis<void*>(0x00422270, eng0);
    uint32_t local = 0u;
    h2::vcall<uint32_t>(com, 34, h2::gaddr(0x0068AD68), &local);
    ref = local;
    void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, eng1, ref);
}

} // namespace h2::impl
