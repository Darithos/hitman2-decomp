// ZRelayMessageList_RelayMessage -- 0x004A18D0 -- (relaymessage.cpp; called by FrameUpdate at 004A18B5 and Command at 004A1880) hand `arg` to the message handler once for every element
// of the list at this+0x76: handler = [this+0x6E], called as handler->vf71(element, (uint16)[this+0x74], arg).
//
//   uint32_t __thiscall ZRelayMessageList_RelayMessage(void* this, uint32_t arg);   // RET 4; EAX = the CALLER's EAX when the list pointer is null, else the last vf20 result
//
//   list = [this+0x76];  if (list == 0) return /* EAX untouched: entryEax */;
//   list->vf18(&it);                              // call [eax+0x48], slot 18, one stack arg = a 12-byte local iterator, result ignored
//   e = [this+0x76]->vf20(&it);                   // call [eax+0x50], slot 20, one stack arg = &it; EAX = the list's VTABLE pointer at the call (`mov eax,[ecx]` ... `call [eax+0x50]`)
//   if (it[0] == 0) return e;                     // the loop test reads the iterator's first dword, NOT EAX
//   do { [this+0x6E]->vf71(e, (uint16)[this+0x74], arg);      // call [edx+0x11C], slot 71 (0x11C/4), THREE stack args pushed arg, word, e; result ignored
//        e = [this+0x76]->vf20(&it); } while (it[0] != 0);     // [this+0x76] is re-read before every call
//   return e;
//
// EAX AT THE RET: entryEax (null list) or the LAST vf20 result in full. vf20's receiver class is unknown, so both vf20 calls go through a naked preload thunk with EAX = the vtable pointer
// as in the original. Written as a normal function whose second parameter is `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX for it). Receivers unknown: slots 18 / 20
// pop their one argument and slot 71 pops its three (the loop is esp-relative and re-pushes them, so no leftover push is relied on; rule (m) not applied).
// Verified in the function lab (tests/lab/ZRelayMessageList_RelayMessage.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,list ; mov edx,it ; mov eax,[ecx] ; push edx ; call [eax+0x50]    (EAX = the vtable pointer, EDX = &it at the call)
__declspec(naked) uint32_t __stdcall ZRML_RM_Call20(void* /*list*/, void* /*it*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [ecx]
        push edx
        call dword ptr [eax + 0x50]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZRelayMessageList_RelayMessage(void* self, uint32_t entryEax, uint32_t arg) {
    void* list = h2::rdp(self, 0x76);
    if (list == nullptr) return entryEax;
    uint32_t it[3];
    h2::vcall<uint32_t>(list, 18, reinterpret_cast<uint32_t>(it));
    list = h2::rdp(self, 0x76);
    uint32_t e = ZRML_RM_Call20(list, it);
    if (it[0] == 0u) return e;
    do {
        void* const handler = h2::rdp(self, 0x6E);
        const uint32_t w = h2::rd<uint16_t>(self, 0x74);
        h2::vcall<uint32_t>(handler, 71, e, w, arg);
        list = h2::rdp(self, 0x76);
        e = ZRML_RM_Call20(list, it);
    } while (it[0] != 0u);
    return e;
}

} // namespace h2::impl
