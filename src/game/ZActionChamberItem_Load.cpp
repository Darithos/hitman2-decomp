// ZActionChamberItem_Load -- 0x00485D90 -- ZActionChamberItem::Load(ZLoadGame&) (zlnkwhandsactions.cpp): read the time (this+0x2C) and a flag byte from the save stream and, when the flag is set, read
// a slot number 1..6 and copy the matching one of six dword fields of the action into this+0x28 (a switch through the jump table at 0x00485E38).
//
//   uint32_t __thiscall ZActionChamberItem_Load(void* this, void* stream);      // RET 4; EAX: see below
//
//   0x0042BDE0(stream, this+0x2C);                       // dword operator>>, RET 4, `mov eax,esi`
//   flag = 0;  r2 = 0x0042BE20(stream, &flag);           // byte operator>> into the 4-byte local (`push ecx`), RET 4; only AL of the local is tested
//   if (AL(flag) == 0) return (r2 & 0xFFFFFF00) | 0;     // `mov al,[local] ; test al,al ; jz`: EAX = the byte read operator's EAX with AL = the flag
//   0x0042BDE0(stream, &v);                              // the slot number into the second local (`[esp+8]`)
//   switch (v - 1) {                                     // unsigned `ja` bound 5, jump table 0x00485E38 = { 0x485DD5, 0x485DE1, 0x485DED, 0x485DF9, 0x485E05, 0x485E11 }
//       case 0: this[0x28] = this[0x10]; EAX = 0;  case 1: this[0x28] = this[0x14]; EAX = 1;  case 2: this[0x28] = EAX = this[0x1C];
//       case 3: this[0x28] = this[0x18]; EAX = 3;  case 4: this[0x28] = this[0x20]; EAX = 4;  case 5: this[0x28] = EAX = this[0x24];
//       default: hook = [0x006A8C88]; if (hook == 0) INT3 (the next instruction is the common exit, EAX = 0); else return hook();      // `call eax`, EAX = the hook pointer at the call
//   }
//
// EAX at each exit is whatever the compiled code left: the case index (`dec eax`) for the cases that load through ECX / EDX, the loaded dword for cases 2 and 5, the hook's result for the default case
// (callee-EAX rule: naked preload thunk with EAX = the hook pointer, mock = naked pass-through). Callees (RET n read from their asm): 0x0042BDE0 / 0x0042BE20 RET 4. The two stack locals are 4-byte
// slots (the flag byte is read into the low byte of an uninitialised dword and only AL is tested). Coverage: the INT3 of the null-handler path (+0x9E) is not driven, cov_waiver +0x9E.
// Verified in the function lab (tests/lab/ZActionChamberItem_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,fn ; call eax    -- the hook is entered with EAX = its own address
__declspec(naked) uint32_t __stdcall ZACI_CallHook(uintptr_t /*fn*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        call eax
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZActionChamberItem_Load(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x2C);
    uint32_t flag = 0;
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE20, stream, reinterpret_cast<uint32_t>(&flag));
    if ((flag & 0xFFu) == 0u) return (r2 & 0xFFFFFF00u);
    uint32_t v;
    h2::callThis<uint32_t>(0x0042BDE0, stream, reinterpret_cast<uint32_t>(&v));
    const uint32_t idx = v - 1u;
    switch (idx) {
        case 0: h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(self, 0x10)); return 0u;
        case 1: h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(self, 0x14)); return 1u;
        case 2: { const uint32_t x = h2::rd<uint32_t>(self, 0x1C); h2::wr<uint32_t>(self, 0x28, x); return x; }
        case 3: h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(self, 0x18)); return 3u;
        case 4: h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(self, 0x20)); return 4u;
        case 5: { const uint32_t x = h2::rd<uint32_t>(self, 0x24); h2::wr<uint32_t>(self, 0x28, x); return x; }
        default: break;
    }
    const uint32_t hook = h2::g<uint32_t>(0x006A8C88);
    if (hook == 0u) { __debugbreak(); return 0u; }
    return ZACI_CallHook(hook);
}

} // namespace h2::impl
