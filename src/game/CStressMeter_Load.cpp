// CStressMeter_Load -- 0x00560160 -- stressmeter.cpp: read the stress meter's persistent fields from a load stream (after re-reading its inputs).
//
//   uint32_t __thiscall CStressMeter_Load(void* this, void* stream);     // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1
//
//   [this+8] &= ~0x40;                                  (the flags dword is read before the vtable pointer, the store comes before the call)
//   r = this->vf9();                                    // [[this]+0x24], no stack argument (receiver = own this, class family of CStressMeter; pop 0: nothing is pushed before it)
//   0x0055FA90(this, r);                                // ReadInput(DBREAD*), __thiscall, RET 4
//   RI(off) = 0x0042BDE0(stream, this+off)   ZLoadGame::operator>>(int*),  __thiscall, RET 4, returns the stream (`mov eax,esi`, a full EAX)
//   RB(off) = 0x0042BE20(stream, this+off)   ZLoadGame::operator>>(bool*), __thiscall, RET 4, same
//   RI(0x8E) RI(0x92) RI(0x96) RI(0x9A) RI(0x9E) RI(0xA2) RI(0xCE) RI(0xD2) RB(0xDA) RB(0xDB) RI(0xCE) RI(0xD2) RI(0xD6) RB(0xDA) RI(0x92) RI(0xE6) RB(0xEA) RI(0xEB) RI(0xEF)
//   return true;
// EAX: the vf9 callee may return without writing EAX; the original enters it with EAX = the vtable pointer ([this]) and passes the result on to 0x0055FA90, so the call goes through a naked preload
// thunk (CStressMeter_Load_VCall9: ECX = this, EAX = vtable pointer). The function ends `mov al,1`: bits 8..31 = the last stream call's result (a full EAX): returned as uint32_t.
// Verified in tests/lab/CStressMeter_Load.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = obj ; eax = vt ; call [eax+0x24]   (no stack argument, RET 0)
__declspec(naked) uint32_t __stdcall CStressMeter_Load_VCall9(void* /*obj*/, uint32_t /*vt*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        call dword ptr [eax + 24h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CStressMeter_Load(void* self, void* /*edx*/, void* stream) {
    uint32_t last = 0;
    auto RI = [&](uint32_t off) { last = h2::callThis<uint32_t>(0x0042BDE0, stream, reinterpret_cast<uintptr_t>(self) + off); };
    auto RB = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BE20, stream, reinterpret_cast<uintptr_t>(self) + off); };

    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    const uint32_t r = CStressMeter_Load_VCall9(self, vt);
    h2::callThis<uint32_t>(0x0055FA90, self, r);
    RI(0x8E); RI(0x92); RI(0x96); RI(0x9A); RI(0x9E); RI(0xA2); RI(0xCE); RI(0xD2);
    RB(0xDA); RB(0xDB);
    RI(0xCE); RI(0xD2); RI(0xD6);
    RB(0xDA);
    RI(0x92); RI(0xE6);
    RB(0xEA);
    RI(0xEB); RI(0xEF);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
