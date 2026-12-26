// FUN_004121a0 -- 0x004121A0 -- when byte this+0x6E is set, derive two floats from the system interface (g_pSysInterface 0x006A8C64):
//   sys+0x7F0 = K1 / (float)sys[+0x40]            (K1 = .rdata float 0x0063B7E8)
//   global 0x006A5AD0 = (float)(int)sys[+0x38] * K2   (K2 = .rdata float 0x0063B854)
//
//   uint32_t __thiscall FUN_004121a0(void* this);          // plain RET, no stack argument (caller 0x00411F5C: mov ecx,esi ; call)
//
// mov al,[ecx+0x6E] ; test al,al ; jz ret
// mov eax,[g] ; fld [eax+0x40] ; fdivr [K1] ; fstp [eax+0x7F0]
// mov eax,[g] ; fild [eax+0x38] ; fmul [K2] ; fstp [0x006A5AD0] ; ret
//
// EAX: byte flag == 0 -> only AL was written (AL = 0): EAX = (entry EAX & 0xFFFFFF00) = `entryEax`; flag set -> EAX = the SECOND read of g_pSysInterface (the pointer).
// The global g_pSysInterface is read TWICE (the original reloads it); 0x006A5AD0 is WRITTEN (the static scan lists it as read only). The x87 ops run in __asm on the raw dwords
// so the live precision control / NaN payloads behave exactly like the original (FNLAB_PC 24 / 53). Verified in the function lab (tests/lab/FUN_004121a0.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004121a0(void* self, uint32_t entryEax) {
    if (h2::rd<uint8_t>(self, 0x6E) == 0) return entryEax & 0xFFFFFF00u;
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t k1 = h2::g<uint32_t>(0x0063B7E8);
    const uint32_t d = h2::rd<uint32_t>(sys, 0x40);
    uint32_t r1;
    __asm {
        fld   dword ptr [d]
        fdivr dword ptr [k1]
        fstp  dword ptr [r1]
    }
    h2::wr<uint32_t>(sys, 0x7F0, r1);
    void* const sys2 = h2::gp(0x006A8C64);
    const int32_t iv = h2::rd<int32_t>(sys2, 0x38);
    const uint32_t k2 = h2::g<uint32_t>(0x0063B854);
    uint32_t r2;
    __asm {
        fild  dword ptr [iv]
        fmul  dword ptr [k2]
        fstp  dword ptr [r2]
    }
    h2::gset<uint32_t>(0x006A5AD0, r2);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys2));
}

} // namespace h2::impl
