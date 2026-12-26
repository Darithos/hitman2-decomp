// CMsgForwardToActors_Load -- 0x00488880 -- CMsgForwardToActors::Load(ZLoadGame*) (action.cpp): restore the event's state from a save stream.
//
//   uint32_t __thiscall CMsgForwardToActors_Load(void* this, void* stream);     // RET 4; EAX = 1 in AL ONLY (`mov al,1`), see below
//
//   [this+8] &= 0xFFFFFFBF;                                             // read, and, store (no call in between)
//   0x0042BDA0(stream, this+0x72);   0x0042BDA0(stream, this+0x74);     // operator>>(ushort&): __thiscall, 1 stack arg (RET 4), result ignored
//   0x0042BDE0(stream, this+0x76);                                      // operator>>(float&/uint&): __thiscall, 1 stack arg (RET 4)
//   flag = <dword>;  0x0042BDE0(stream, &flag);                         // the pointer is the address of the function's OWN STACK ARGUMENT slot ([esp+0xc]: `lea eax,[esp+0xc]`), which the callee overwrites
//                                                                       // with 4 bytes; the value is then re-read from that slot (`mov eax,[esp+0xc]`)
//   if (flag != 0) {
//       sys = [0x006A8C64] (unchecked);  list = [[sys+0x98]+0xAD8];
//       r = list->vf144(0x006864E0 /* "TrackLinkObjects" */, 0);        // slot 144 (0x240), RET 8; EAX at the call = [list] (the vtable pointer, `mov eax,[ecx]`)
//       [this+0x7A] = r;                                                // EAX = r
//   } else EAX = flag (0);
//   al = 1;  return;                                                    // `mov al,1`: EAX = (EAX & 0xFFFFFF00) | 1 = (r & 0xFFFFFF00) | 1, or 1 when flag == 0
//
// Callee-EAX: the slot-144 call goes through a naked thunk that enters with EAX = the vtable pointer, like the original; its result's upper 24 bits reach the function's EAX (partial write `mov al,1`).
// The stack local `flag` is 4 bytes (R2: the original's slot is the 4-byte argument, the callee writes 4 bytes); it starts as the stream pointer (the arg's value) like the original's slot.
// x87: none. Slot 144 receiver [[sys+0x98]+0xAD8]: class not identified, pops 2 (RET 8) as the original's own `pop edi ; pop esi ; ret 4` frame requires; no leftover push: not a rule (m) case.
// Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked), read once, only when flag != 0. PS2 twin CMsgForwardToActors::Load: same shape.
// Verified in the function lab (tests/lab/CMsgForwardToActors_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 0 ; push 0x006864E0 ; call [eax+0x240]   (EAX = the vtable pointer at the call, callee pops 8)
__declspec(naked) uint32_t __stdcall CMFTAL_CallFind(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0
        push 0x006864E0
        call dword ptr [eax + 0x240]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CMsgForwardToActors_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t fl = h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu;
    h2::wr<uint32_t>(self, 0x8, fl);
    h2::callThis<uint32_t>(0x0042BDA0, stream, static_cast<uint8_t*>(self) + 0x72);
    h2::callThis<uint32_t>(0x0042BDA0, stream, static_cast<uint8_t*>(self) + 0x74);
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x76);
    volatile uint32_t flag = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0042BDE0, stream, const_cast<uint32_t*>(&flag));
    uint32_t eax = flag;
    if (eax != 0u) {
        void* const sys = h2::gp(0x006A8C64);
        void* const list = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
        eax = CMFTAL_CallFind(list);
        h2::wr<uint32_t>(self, 0x7A, eax);
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
