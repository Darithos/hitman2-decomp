// FUN_005bf550 -- 0x005BF550 -- zbasegeom.cpp: a ZBaseGeom load-from-stream body (reads the control flags, the optional transform block and the room index,
// re-attaches the geom to its room, lets the extra geom load itself, then applies the flags through SetControl).
//
//   uint32_t __thiscall FUN_005bf550(ZBaseGeom* this, ZStream* s);   // RET 4; ECX = this
//
//   s->vf6(this+0x59, 1);  s->vf6(&flags, 4);  flags &= ~0x40000000;          // vf6 = +0x18, 2 stack arguments (read n bytes); flags lives in the pushed-ECX slot
//   if (flags & 0x100000) { s->vf6(this, 0x24); s->vf6(this+0x24, 0xC); s->vf6(this+0x30, 0xC); s->vf6(this+0x40, 0xC); s->vf6(this+0x4C, 4); s->vf6(this+0x68, 4); }
//   if (flags & 0x40000) {
//       rooms = (*g_pSysInterface)->[0x98]->[4]   (re-read before every call: [[0x006643D8]] = g_pSysInterface 0x006A8C64);
//       if (w = [this+0x5C] (word)) rooms->vf23(w);                              // +0x5C, 1 stack argument, result unused
//       s->vf6(&idx, 2);  (the original reads the word into its own argument slot: writes own arg slot)
//       if (idx != 0xFFFF) {
//           room = [rooms->vf19() + idx*0x70 + 0x54];                            // +0x4C, no stack argument
//           c = [this+0x3C];
//           if ((c & 0x40000) && (c & 0x4000) && !(c & 0x200C00)) {
//               if (!(w = [this+0x5C]) || !rooms->vf23(w)) { x = rooms->vf20(); [this+0x5C] = x ? (word) rooms->vf22(x) : 0; }   // +0x50 none, +0x58 one
//               rec = [this+0x5C] ? rooms->vf23([this+0x5C]) : 0;  rec->+0x18 = room;
//           }
//       }
//   }
//   if ((e = [this+0x54]) && !(AL of e->vf6(s))) return that EAX;              // +0x18, 1 stack argument; callee-EAX: entered with EAX = e's vtable pointer
//   flags |= 0x1000000;  r = SetControl(flags, ~flags) (0x005BBFA0, RET 8; entered with EAX = flags);  return (r & 0xFFFFFF00) | 1;
//
// EAX: AL = 0 from e->vf6 with that callee's upper 24 bits, or 1 with 0x005BBFA0's upper 24 bits. Both calls go through naked preload thunks (callee-EAX rule).
// Receiver unknown slot 6 (the stream s and the extra geom [this+0x54]: loaded pointers), rooms manager slots 19 / 20 / 22 / 23 (a loaded pointer).
// writes own arg slot (the original; here the word is read into a local copy of the argument). cov_waiver +0x19B..+0x19C (0x005BF6EB `xor eax,eax`): the only
// way to it gives EAX = 0 and the next store `mov [eax+0x18],ebx` is the original's own page-0 write: not driven; same for +0x171..+0x176 (0x005BF6C1, the store of 0
// that leads there).
// Verified in the function lab (tests/lab/FUN_005bf550.cpp). Not hooked into the game. Size 474 as assigned.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = e, EAX = [e] (the vtable pointer, as the original has it), push s, call [eax+0x18]: the callee's EAX is returned as it leaves it.
__declspec(naked) uint32_t __stdcall FUN_005bf550_ExtraLoad(void* /*e*/, void* /*s*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 18h]
        ret  8
    }
}
// ECX = self, EAX = flags, push ~flags, push flags, call fn (0x005BBFA0 resolved): the callee's EAX is returned as it leaves it.
__declspec(naked) uint32_t __stdcall FUN_005bf550_SetControl(uintptr_t /*fn*/, void* /*self*/, uint32_t /*flags*/) {
    __asm {
        mov  eax, dword ptr [esp + 12]
        mov  ecx, eax
        not  ecx
        push ecx
        push eax
        mov  ecx, dword ptr [esp + 16]
        call dword ptr [esp + 12]
        ret  12
    }
}
void* FUN_005bf550_Rooms() { return h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 4); }
} // namespace

uint32_t __fastcall FUN_005bf550(void* self, void* /*edx*/, void* s) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    uint32_t flags;
    h2::vcall<uint32_t>(s, 6, t + 0x59, 1u);
    h2::vcall<uint32_t>(s, 6, &flags, 4u);
    flags &= 0xBFFFFFFFu;
    if (flags & 0x100000u) {
        h2::vcall<uint32_t>(s, 6, t, 0x24u);
        h2::vcall<uint32_t>(s, 6, t + 0x24, 0xCu);
        h2::vcall<uint32_t>(s, 6, t + 0x30, 0xCu);
        h2::vcall<uint32_t>(s, 6, t + 0x40, 0xCu);
        h2::vcall<uint32_t>(s, 6, t + 0x4C, 4u);
        h2::vcall<uint32_t>(s, 6, t + 0x68, 4u);
    }
    if (flags & 0x40000u) {
        uint32_t w = h2::rd<uint16_t>(t, 0x5C);
        if (w != 0) h2::vcall<uint32_t>(FUN_005bf550_Rooms(), 23, w);
        uint32_t argSlot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s));
        h2::vcall<uint32_t>(s, 6, &argSlot, 2u);
        const uint32_t idx = argSlot & 0xFFFFu;
        if (idx != 0xFFFFu) {
            const uint8_t* const base = h2::vcall<uint8_t*>(FUN_005bf550_Rooms(), 19);
            const uint32_t room = h2::rd<uint32_t>(base, idx * 0x70u + 0x54u);
            const uint32_t c = h2::rd<uint32_t>(t, 0x3C);
            if ((c & 0x40000u) && (c & 0x4000u) && !(c & 0x200C00u)) {
                w = h2::rd<uint16_t>(t, 0x5C);
                if (w == 0 || h2::vcall<uint32_t>(FUN_005bf550_Rooms(), 23, w) == 0) {
                    const uint32_t x = h2::vcall<uint32_t>(FUN_005bf550_Rooms(), 20);
                    if (x != 0) h2::wr<uint16_t>(t, 0x5C, static_cast<uint16_t>(h2::vcall<uint32_t>(FUN_005bf550_Rooms(), 22, x)));
                    else h2::wr<uint16_t>(t, 0x5C, 0);
                }
                w = h2::rd<uint16_t>(t, 0x5C);
                uint8_t* const rec = w ? h2::vcall<uint8_t*>(FUN_005bf550_Rooms(), 23, w) : nullptr;
                h2::wr<uint32_t>(rec, 0x18, room);
            }
        }
    }
    void* const e = h2::rdp(t, 0x54);
    if (e != nullptr) {
        const uint32_t r = FUN_005bf550_ExtraLoad(e, s);
        if ((r & 0xFFu) == 0) return r;
    }
    flags |= 0x1000000u;
    return (FUN_005bf550_SetControl(h2::resolveCall(0x005BBFA0), self, flags) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
