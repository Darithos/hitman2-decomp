// ZBreath::AddBreath -- 0x0042DD40 -- zboneparticle.cpp: registers a breath-particle source object in the table of this breath system (records of 0x20 bytes, [this+0x1C] entries, table [this+0x20]).
//   now = [g_pSysInterface + 0x38];  for (i = 0; i < [this+0x1C]; ++i) { rec = table[i];  if ((int32)(now - [rec]) > 0x888) 0x0042D0B0(this, i) }   // removal of stale records; the count is re-read
//   rec is left as the LAST record visited (or a1 itself when the table was empty)
//   0x005BE310([this+8], 1) ; r = 0x0042D020(this, [a1 + 8], 0x17)      // index of an existing record for (a1->id, 0x17), or -1
//   if (r != -1) { [rec+8] += 1 ; return r }
//   if ([this+0x1C] == 8) return -1                                       // table full
//   v = a1->vf157([this+8], 0x17, 0, 0)  (+0x274, 4 args; EAX at entry = [this+8])  ;  if ((v & 0xFF) == 0) return v
//   rec = table[count++] ; [rec+0x10] = 0x00424310(engine = [g_pSysInterface+0x98], a1) ; [rec+0xC] = 0x17 ; [rec+8] = 0
//   p = g_pSysInterface + 0x38 ; if (rec != p) [rec] = [p] ;  [rec+8] += 1 ; return p
//
//   uint32_t __thiscall ZBreath_AddBreath(void* this, void* a1);   // RET 4
//   EAX at the RET (always written in full): r (0x0042D020: every path writes EAX), -1, v (the vf157 result, entered with EAX = [this+8]: partial-EAX callee, naked preload thunk and a naked
//   pass-through mock in the lab), or g_pSysInterface + 0x38 (the address of the time field, from `lea eax,[ecx+0x38]`).
//   0x00424310 = `mov ecx,[ecx+4] ; jmp 0x004283E0` (tail to a RET 4 function): called as __thiscall with one stack arg; its result is only STORED ([rec+0x10]); 0x004283E0 writes EAX on every path.
//   0x0042D0B0 / 0x005BE310 results are dead. receiver unknown slot 157 (a1's class not identified).
//   Global: g_pSysInterface 0x006A8C64 (pointer, unchecked; read at entry for +0x38, and re-read twice on the success path as in the original).
// Verified in the function lab (tests/lab/ZBreath_AddBreath.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// a1->vf157(a, 0x17, 0, 0) entered with EAX = a (the original has just loaded [this+8] into EAX), 4 stack args.
__declspec(naked) uint32_t __stdcall ZBreath_AddBreath_Vf157(void* /*a1*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push 0
        push 0
        push 0x17
        push eax
        call dword ptr [edx + 0x274]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZBreath_AddBreath(void* self, void* /*edx*/, void* a1) {
    const uint32_t now = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38);
    uint32_t n = h2::rd<uint32_t>(self, 0x1C);
    void* rec;
    if (n != 0) {
        uint32_t i = 0;
        do {
            rec = h2::rdp(h2::rdp(self, 0x20), i * 4);
            if (static_cast<int32_t>(now - h2::rd<uint32_t>(rec, 0)) > 0x888) h2::callThis<uint32_t>(0x0042D0B0, self, i);
            n = h2::rd<uint32_t>(self, 0x1C);
            ++i;
        } while (i < n);
    } else {
        rec = a1;
    }
    h2::callThis<uint32_t>(0x005BE310, h2::rdp(self, 8), 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x0042D020, self, h2::rd<uint32_t>(a1, 8), 0x17u);
    if (r == 0xFFFFFFFFu) {
        if (h2::rd<uint32_t>(self, 0x1C) == 8) return r;
        const uint32_t v = ZBreath_AddBreath_Vf157(a1, h2::rd<uint32_t>(self, 8));
        if ((v & 0xFFu) == 0) return v;
        const uint32_t cnt = h2::rd<uint32_t>(self, 0x1C);
        void* const tab = h2::rdp(self, 0x20);
        h2::wr<uint32_t>(self, 0x1C, cnt + 1);
        rec = h2::rdp(tab, cnt * 4);
        const uint32_t id = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), a1);
        h2::wr<uint32_t>(rec, 0x10, id);
        h2::wr<uint32_t>(rec, 0x0C, 0x17u);
        h2::wr<uint32_t>(rec, 0x08, 0u);
        void* const timep = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
        if (rec != timep) h2::wr<uint32_t>(rec, 0, h2::rd<uint32_t>(timep, 0));
        h2::wr<uint32_t>(rec, 0x08, h2::rd<uint32_t>(rec, 0x08) + 1);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(timep));
    }
    h2::wr<uint32_t>(rec, 0x08, h2::rd<uint32_t>(rec, 0x08) + 1);
    return r;
}

} // namespace h2::impl
