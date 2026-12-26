// ZHM2Camera1stp_Load -- 0x004ECDB0 -- save-game reader of the first-person camera: InitData-like helper, base Load, then streams the fields back from the ZLoadGame `s` (operator>> overloads
// 0x0042BDE0 dword (RET 4, pointer), 0x0042BEA0 12-byte vector, 0x0042BE20 bool), resolves a geometry reference and re-runs the helper.
//
//   uint32_t __thiscall ZHM2Camera1stp_Load(ZHM2Camera1stp* this, ZLoadGame* s);   // RET 4; EAX = (EAX of the final 0x004ECE60 call & 0xFFFFFF00) | 1  (mov al,1)
//
// callThis(0x004ECE60, this);  callThis(0x004EAC60, this, s);                        // helper (plain RET) and base Load (RET 4)
// *s >> this->0x1A1;  >> 0x1A5;  >> 0x1A9;  >> (float[3])(this + 0x1AD);  >> 0x1DD;  >> tmp;   // tmp = a 4-byte local (push ecx slot of the original's frame)
// this->0x1E2 = 0x00424330([g_pSysInterface+0x98], tmp);  *s >> (bool)(this + 0x1E1);  *s >> this->0x1E6;
// callThis(0x004ECE60, this);  return AL = 1;
//
// Callee-EAX: the LAST call 0x004ECE60 (InitData) ends in `call 0x004206E0 ; mov [esi+0x1EA],ax ; ret`, i.e. the EAX it leaves is whatever 0x004206E0 (RegisterZMsg, ushort result) leaves, and the EAX
// at ITS entry is the result of the preceding operator>> call (`mov eax,esi` = s; the original's EAX at the call). The call therefore goes through a naked thunk that loads ECX and EAX first
// (CallThisEax0, the pattern of ZLNKOBJ_vf110); the lab mock of 0x004ECE60 is a naked pass-through that sometimes returns its entry EAX / only AL replaced.
// Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked), read once after the operator>> call.
// Verified in the function lab (tests/lab/ZHM2Camera1stp_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZHM2Camera1stp_Load_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHM2Camera1stp_Load(void* self, void* /*edx*/, void* s) {
    uint32_t tmp = 0;                                                  // the original's 4-byte frame slot [esp+8] (push ecx), written by the callee
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x004ECE60, self);
    h2::callThis<uint32_t>(0x004EAC60, self, s);
    h2::callThis<uint32_t>(0x0042BDE0, s, base + 0x1A1);
    h2::callThis<uint32_t>(0x0042BDE0, s, base + 0x1A5);
    h2::callThis<uint32_t>(0x0042BDE0, s, base + 0x1A9);
    h2::callThis<uint32_t>(0x0042BEA0, s, base + 0x1AD);
    h2::callThis<uint32_t>(0x0042BDE0, s, base + 0x1DD);
    h2::callThis<uint32_t>(0x0042BDE0, s, &tmp);
    const uint32_t t = *static_cast<volatile uint32_t*>(&tmp);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424330, engine, t);
    h2::wr<uint32_t>(self, 0x1E2, ref);
    h2::callThis<uint32_t>(0x0042BE20, s, base + 0x1E1);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, s, base + 0x1E6);
    const uint32_t last = ZHM2Camera1stp_Load_CallThisEax0(h2::resolveCall(0x004ECE60), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r2);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
