// ZHITMAN2_IsItemInInventory -- 0x0051A4A0 -- zhitman2.cpp: search the character's inventory (the container identified by the id word [this+0xFAA]) for an item whose name equals a1; returns the item's
// pointer (GeomRef -> pointer through 0x00424310) or 0. With a2 != 0 the name is the item's type name (item->vf177()->[+4], "" default 0x00684A94) and a match stops the loop when strcmp == 0;
// with a2 == 0 the name is [item+4] and the loop stops when strcmp == 0 as well. Only items for which vf115(0x001007D1) answers true are examined.
//
//   uint32_t __thiscall ZHITMAN2_IsItemInInventory(void* this, const char* a1, uint8_t a2);      // RET 8; EAX = the 0x00424310 result of the found item, else 0
//
//   this->vf70((uint32_t)w[+0xFAA], &loc[0], 0);                          // [[this]+0x118]: begin; loc[0] = iterator object (0 = empty)
//   it = loc[0]; if (!it) return 0;
//   it->vf18(&loc[1]);   r = it->vf20(&loc[1]);   if (!loc[1]) return 0;     // [[it]+0x48] / [[it]+0x50]: first / next; the loop re-reads loc[0] before every `next`
//   loop: item = 0x00424330([[sys]+0x98], r);                              // GeomRefToPtr
//         if (item && item->vf115(0x001007D1) /*AL*/) {                     // [[item]+0x1CC], one argument
//             name = a2 ? item->vf177()->[+4] : [item+4]; if (!name) name = 0x00684A94;   // [[item]+0x2C4], no argument
//             if (0x00619070(name, a1) == 0) return 0x00424310([[sys]+0x98], item);      // __cdecl, two arguments (EAX = 0 at the call)
//         }
//         r = loc[0]->vf20(&loc[1]); if (!loc[1]) return 0;  goto loop;
//
// Locals: the original reserves 16 bytes (`sub esp,0x10`); loc[4] here (R2: the mocks write the whole 16 / 12-byte regions behind &loc[0] / &loc[1]).
// Callee-EAX: the 0x00424310 / 0x00424330 targets start with `mov eax,[esp+4]` (0x004283E0), i.e. write all of EAX, so a plain call returns their result. The vf20 result `r` is passed on as an argument, so
// the vf20 calls go through a naked thunk that enters with the original's EAX (first call: the vtable pointer `mov eax,[ecx]`; loop call: the address of loc[1], `lea eax,[esp+0x10]`) and the lab mock
// sometimes returns its entry EAX (only checked on the first call: the second entry EAX is a stack address).
// Receivers: the item is of the ZItem family (slot 177 = ZItem_vf177, pops 0, no push: the audit's ZBUTTON / ZWINDOWS candidates are not this receiver); vf70 / vf18 / vf20 receivers are the container
// and its iterator (classes unknown, pops from the pushes: 12 / 4 / 4). Global read: 0x006A8C64 (pointer, four times).
// Verified in the function lab (tests/lab/ZHITMAN2_IsItemInInventory.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,it ; mov eax,eaxIn ; mov edx,[ecx] ; push p ; call [edx+0x50]
__declspec(naked) uint32_t __stdcall IsItemInInv_CallNext(void* /*it*/, void* /*p*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 12]
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 50h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_IsItemInInventory(void* self, void* /*edx*/, const char* a1, uint32_t a2) {
    uint32_t loc[4];                                                        // sub esp,0x10 in the original
    const uint32_t id = h2::rd<uint16_t>(self, 0xFAA);
    h2::vcall<uint32_t>(self, 70, id, static_cast<void*>(&loc[0]), 0u);     // vtable of this read before the id word (`mov eax,[ecx]` first)
    void* it = reinterpret_cast<void*>(static_cast<uintptr_t>(loc[0]));
    if (it == nullptr) return 0u;
    h2::vcall<uint32_t>(it, 18, static_cast<void*>(&loc[1]));
    it = reinterpret_cast<void*>(static_cast<uintptr_t>(loc[0]));
    uint32_t r = IsItemInInv_CallNext(it, static_cast<void*>(&loc[1]), h2::rd<uint32_t>(it, 0));
    if (loc[1] == 0) return 0u;
    const uint8_t bl = static_cast<uint8_t>(a2);
    for (;;) {
        void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const item = h2::callThis<void*>(0x00424330, engine, r);
        if (item != nullptr && static_cast<uint8_t>(h2::vcall<uint32_t>(item, 115, 0x001007D1u)) != 0) {
            const char* name;
            if (bl != 0) {
                void* const tobj = h2::vcall<void*>(item, 177);
                name = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::rd<uint32_t>(tobj, 4)));
            } else {
                name = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::rd<uint32_t>(item, 4)));
            }
            if (name == nullptr) name = static_cast<const char*>(h2::gaddr(0x00684A94));
            if (h2::callCdecl<uint32_t>(0x00619070, name, a1) == 0u) {
                void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
                return h2::callThis<uint32_t>(0x00424310, engine2, item);
            }
        }
        it = reinterpret_cast<void*>(static_cast<uintptr_t>(loc[0]));
        r = IsItemInInv_CallNext(it, static_cast<void*>(&loc[1]), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&loc[1])));
        if (loc[1] == 0) return 0u;
    }
}

} // namespace h2::impl
