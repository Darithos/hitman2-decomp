// FUN_00593df0 -- 0x00593DF0 -- undercarriagecar.cpp: initialise a vehicle's undercarriage from two 3-vectors (a1 = the origin, a2 = the axis), run the setup updates and copy the clock.
//
//   uint32_t __thiscall FUN_00593df0(void* this, const void* a1, const void* a2);   // RET 8; ECX = this (`mov esi,ecx`), two stack arguments (pointers to 3-dword vectors)
//
//   [this+0..8] = a1[0..2];  [this+0x4C] = a2[0];  [this+0x50] = a2[1];  [this+0x54] = a2[2];  [this+0x50] = 0;                       // edi = this+0x4C
//   [this+0x58] = [this+0x4C];  [this+0x5C] = [this+0x50];  [this+0x60] = [this+0x54];  ebx = this+0xC;
//   0x005C4090(ecx = ebx, edx = edi, 0);                      // TRUE register convention: ECX and EDX inputs + one stack argument, RET 4 (called as a __fastcall function pointer: the registers reach it)
//   [this+0x84]->slot32(ebx, this);                           // 0x80 / 4, two stack arguments; receiver unknown (2 pops assumed)
//   0x00593EC0(ecx = this);  0x005949F0(ecx = this);  0x00594C80(ecx = this);                        // plain-RET thiscalls (0x00593EC0 verified in FUN_00593ec0)
//   0x00594FC0(ecx = this, ebx, edi, [this+0x38], [this+0x30]);   // __thiscall RET 16, four stack arguments
//   [this+0x84]->slot32(ebx, this);  0x00594480(ecx = this);  [this+0x84]->slot32(ebx, this);
//   p = [g_pSysInterface] + 0x38;  if (this+0x48 != p) [this+0x48] = [p];  return p;                    // EAX = p (`lea eax,[ecx+0x38]`; fully written on both paths)
//
// Written as C++ (straight line). 0x005C4090 reads EDX on entry (`mov edx,edi` is its input): it is called through a __fastcall function pointer from h2::resolveCall (ECX and EDX both reach it, the
// stack depth is the original's: coordinator rule for EDX-input callees); no EDX is read after any call. Globals: 0x006A8C64 (g_pSysInterface, unchecked pointer) read once.
// Verified in the function lab (tests/lab/FUN_00593df0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00593df0(void* self, void* /*edx*/, const void* a1, const void* a2) {
    typedef void(__fastcall * Fn5C4090)(void*, void*, uint32_t);
    h2::wr<uint32_t>(self, 0, h2::rd<uint32_t>(a1, 0));
    h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(a1, 4));
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(a1, 8));
    uint8_t* const edi = static_cast<uint8_t*>(self) + 0x4C;
    h2::wr<uint32_t>(self, 0x4C, h2::rd<uint32_t>(a2, 0));
    h2::wr<uint32_t>(self, 0x50, h2::rd<uint32_t>(a2, 4));
    h2::wr<uint32_t>(edi, 8, h2::rd<uint32_t>(a2, 8));
    h2::wr<uint32_t>(self, 0x50, 0u);
    h2::wr<uint32_t>(self, 0x58, h2::rd<uint32_t>(edi, 0));
    h2::wr<uint32_t>(self, 0x5C, h2::rd<uint32_t>(edi, 4));
    const uint32_t e8 = h2::rd<uint32_t>(edi, 8);
    uint8_t* const ebx = static_cast<uint8_t*>(self) + 0xC;
    h2::wr<uint32_t>(self, 0x60, e8);
    reinterpret_cast<Fn5C4090>(h2::resolveCall(0x005C4090))(ebx, edi, 0u);
    h2::vcall<uint32_t>(h2::rdp(self, 0x84), 32, ebx, self);
    h2::callThis<uint32_t>(0x00593EC0, self);
    h2::callThis<uint32_t>(0x005949F0, self);
    h2::callThis<uint32_t>(0x00594C80, self);
    const uint32_t v30 = h2::rd<uint32_t>(self, 0x30);
    const uint32_t v38 = h2::rd<uint32_t>(self, 0x38);
    h2::callThis<uint32_t>(0x00594FC0, self, ebx, edi, v38, v30);
    h2::vcall<uint32_t>(h2::rdp(self, 0x84), 32, ebx, self);
    h2::callThis<uint32_t>(0x00594480, self);
    h2::vcall<uint32_t>(h2::rdp(self, 0x84), 32, ebx, self);
    uint8_t* const p = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    uint8_t* const q = static_cast<uint8_t*>(self) + 0x48;
    if (q != p) h2::wr<uint32_t>(q, 0, h2::rd<uint32_t>(p, 0));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
