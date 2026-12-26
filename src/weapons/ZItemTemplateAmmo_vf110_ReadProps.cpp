// ZItemTemplateAmmo vtable slot 110 (ReadProps) -- 0x00478670 -- read the ammo template's properties from a property stream.
//
//   uint32_t __thiscall ZItemTemplateAmmo_vf110_ReadProps(ZItemTemplateAmmo* this, void* stream);   // RET 4; EAX = the result of the last call (0x005BF900)
//
// 0x00472B90(this, stream)                       (__thiscall, the ZItemTemplate base read; result ignored)
// 0x005C0460(stream, this+0x7C, 1)               ProjectilesPerMagazine  (int)
// 0x005C0150(stream, this+0x84, 1)               NearDamage              (float)
// 0x005C0150(stream, this+0x88, 1)               FarDamage               (float)
// 0x005C0460(stream, &type, 1);  this->0x8C = type    Type: read into the function's OWN ARGUMENT SLOT (`lea eax,[esp+0x10]` = the incoming stack arg; 4 bytes,
//                                                the slot held `stream` before the call) and then stored; the slot is re-read after the call.
// 0x005C0240(stream, this+0x90, 1)               Projectile (the 5-byte thunk `jmp 0x005C0460`, called by this address)
// 0x005C0240(stream, this+0x94, 1)               Cartridge
// if (AL(0x005BF8E0(stream)) == 3) 0x005C0460(stream, this+0x80, 1);  else this->0x80 = 1;      ProjPerShot (optional, default 1)
// return 0x005BF900(stream);                     // on both paths; its EAX stays in EAX at the RET and callers may read it
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original (only `mov ecx,edi` / `mov [esi+0x80],1` / `cmp al,3` sit in between, none writes EAX):
//   type byte == 3 : the result of the optional 0x005C0460(stream, this+0x80, 1) call (0x00478700);
//   otherwise      : the full result of the 0x005BF8E0 type probe (0x00478716), whose AL was only compared with 3.
// A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first (ZItemTemplateAmmo_vf110_ReadProps_CallEax0).
//
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf110_ReadProps.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItemTemplateAmmo_vf110_ReadProps_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZItemTemplateAmmo_vf110_ReadProps(void* self, void* /*edx*/, void* stream) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<void>(0x00472B90, self, stream);
    h2::callThis<void>(0x005C0460, stream, t + 0x7C, 1u);
    h2::callThis<void>(0x005C0150, stream, t + 0x84, 1u);
    h2::callThis<void>(0x005C0150, stream, t + 0x88, 1u);
    // The original hands the address of its own incoming argument slot to the reader (room: 4 bytes, the reader writes one int for count 1); the slot
    // holds the stream pointer until the reader overwrites it.
    uint32_t type = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<void>(0x005C0460, stream, &type, 1u);
    wr<uint32_t>(self, 0x8C, type);
    h2::callThis<void>(0x005C0240, stream, t + 0x90, 1u);
    h2::callThis<void>(0x005C0240, stream, t + 0x94, 1u);
    uint32_t eax = h2::callThis<uint32_t>(0x005BF8E0, stream);            // the original compares only AL with 3; the full result stays in EAX
    if ((eax & 0xFFu) == 3u) {
        eax = h2::callThis<uint32_t>(0x005C0460, stream, t + 0x80, 1u);
    } else {
        wr<uint32_t>(self, 0x80, 1u);
    }
    return ZItemTemplateAmmo_vf110_ReadProps_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), eax);
}

} // namespace h2::impl
