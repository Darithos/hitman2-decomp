// CMsgForwardToActors_Init -- 0x00488660 -- CMsgForwardToActors::Init(ZGEOM*, DBREAD&) (action.cpp): reads the event's parameters from the script reader and looks up the "TrackLinkObjects" list.
//
//   uint32_t __thiscall CMsgForwardToActors_Init(void* this, uint32_t unusedGeom, void* reader);     // RET 8: two stack arguments, the FIRST is never read, the second is the reader (DBREAD)
//
//   if (!([this+0x08] & 2)) {                                              // byte test
//       word [this+0x72] = (uint16)0x005C1530(reader);                     // operator ushort: __thiscall, no stack arg (RET), only AX is stored
//       word [this+0x74] = (uint16)0x005C1530(reader);
//       float [this+0x76] = (float)0x005C1240(reader);                     // operator float: __thiscall, no stack arg, the value comes back in ST0 and is stored with FSTP dword
//       sys = g_pSysInterface (0x006A8C64, unchecked);  list = [[sys+0x98]+0xAD8];
//       r = list->vf144(0x006864E0 /* "TrackLinkObjects" */, 0);           // slot 144 (0x240), pops 2 (RET 8), EAX at the call = sys (the pointer just loaded)
//       [this+0x7A] = r;   return r;                                       // EAX = the slot's result (callee-EAX: naked preload thunk with EAX = sys, as the original)
//   } else {
//       word [this+0x72] = 0;  word [this+0x74] = 0;  [this+0x76] = 0;  [this+0x7A] = 0;   return 0;      // `xor eax,eax`: EAX = 0 in full
//   }
//
// x87: the only x87 instruction is the FSTP of the 005C1240 result; it is reproduced by `callThis<float>` + a float store (the callee itself is mocked in the lab and not run), as in
// ZCharacterSound_Init. No x87 compare, no status word reaches EAX.
// Slot 144 (0x240): the receiver is the object stored at [[sys+0x98]+0xAD8], class not identified; the call pushes two arguments and the original pops its own frame with `pop edi ; pop esi ; ret 8`, so
// the slot must pop exactly those 2 (the 74 ZGEOM-family tables of the wide set pop 2). No leftover push belongs to a later call: not a rule (m) case. Slot number = (0x240 read by the call)/4, the
// receiver's stored vtable is not known (no constructor identified).
// Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked), read once on the first path; the else path reads no global.
// PS2 twin (CMsgForwardToActors::Init): same shape (field offsets +0x74.. there, +0x72.. on PC; slot +0x244 there); the asm is authoritative.
// Verified in the function lab (tests/lab/CMsgForwardToActors_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push 0 ; push 0x006864E0 ; call [edx+0x240]   (callee pops 8)
__declspec(naked) uint32_t __stdcall CMFTA_CallFind(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        push 0x006864E0
        call dword ptr [edx + 0x240]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CMsgForwardToActors_Init(void* self, void* /*edx*/, uint32_t /*unusedGeom*/, void* reader) {
    if ((h2::rd<uint8_t>(self, 0x08) & 2u) == 0u) {
        const uint32_t a = h2::callThis<uint32_t>(0x005C1530, reader);
        h2::wr<uint16_t>(self, 0x72, static_cast<uint16_t>(a));
        const uint32_t b = h2::callThis<uint32_t>(0x005C1530, reader);
        h2::wr<uint16_t>(self, 0x74, static_cast<uint16_t>(b));
        const float f = h2::callThis<float>(0x005C1240, reader);
        h2::wr<float>(self, 0x76, f);
        void* const sys = h2::gp(0x006A8C64);
        void* const list = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
        const uint32_t r = CMFTA_CallFind(list, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)));
        h2::wr<uint32_t>(self, 0x7A, r);
        return r;
    }
    h2::wr<uint16_t>(self, 0x72, 0);
    h2::wr<uint16_t>(self, 0x74, 0);
    h2::wr<uint32_t>(self, 0x76, 0u);
    h2::wr<uint32_t>(self, 0x7A, 0u);
    return 0u;
}

} // namespace h2::impl
