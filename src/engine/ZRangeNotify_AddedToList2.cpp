// ZRangeNotify_AddedToList2 -- 0x004A0740 -- (rangenotify.cpp; called by ZRangeNotify_Command at 004A01DF) the twin of FUN_004a06c0: look the object whose id is at this+0x82 up in the
// engine's object table and call 0x004A0540(this, element, arg) for every element of that object's list (the list object at obj+0x18). Differences to FUN_004a06c0: the id is read
// from this+0x82 (not 0x86) and the two stack arguments of 0x004A0540 are pushed the other way round (element first, then arg).
//
//   uint32_t __thiscall ZRangeNotify_AddedToList2(void* this, uint32_t arg);   // RET 4; EAX = see below
//
//   eng = [[0x006A8C64] + 0x98];  obj = 0x00424330(eng, [this+0x82]);       // __thiscall, 1 stack arg, RET 4 (`mov ecx,[ecx+4] ; jmp 0x00428470`, writes all of EAX)
//   if (obj == 0 || [obj+0x18] == 0) return obj;
//   [obj+0x18]->vf18(&it);                       // call [edx+0x48], slot 18, one stack arg = a 12-byte local iterator, result ignored
//   e = [obj+0x18]->vf20(&it);                   // call [edx+0x50], slot 20, one stack arg = &it; EAX = &it at the call
//   if (it[0] == 0) return e;                    // the loop test reads the iterator's first dword, NOT EAX
//   do { 0x004A0540(this, e, arg);               // __thiscall, two stack args (pushed arg, then e), RET 8
//        e = [obj+0x18]->vf20(&it); } while (it[0] != 0);          // [obj+0x18] is re-read before each call
//   return e;
//
// EAX AT THE RET: 0 / obj (the 0x00424330 result) on the early exits, else the LAST vf20 result in full. vf20's receiver class is unknown, so both vf20 calls go through a naked preload
// thunk (EAX = &it as in the original's `lea eax,[esp+8]` / `[esp+0xc]`), and the element handed to 0x004A0540 is that EAX. vf18/vf20: `receiver unknown slot 18 / 20`; each call pops
// exactly its one argument (the loop re-pushes it esp-relative), rule (m) not applied. Global: g_pSysInterface 0x006A8C64 (pointer, read once).
// Verified in the function lab (tests/lab/ZRangeNotify_AddedToList2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,list ; mov eax,it ; mov edx,[ecx] ; push eax ; call [edx+0x50]    (EAX = &it at the call)
__declspec(naked) uint32_t __stdcall ZRNAL2_Call20(void* /*list*/, void* /*it*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0x50]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZRangeNotify_AddedToList2(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t id = h2::rd<uint32_t>(self, 0x82);
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng, id);
    if (obj == nullptr) return 0u;
    void* list = h2::rdp(obj, 0x18);
    if (list == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
    uint32_t it[3];
    h2::vcall<uint32_t>(list, 18, reinterpret_cast<uint32_t>(it));
    list = h2::rdp(obj, 0x18);
    uint32_t e = ZRNAL2_Call20(list, it);
    if (it[0] == 0u) return e;
    do {
        h2::callThis<uint32_t>(0x004A0540, self, e, arg);
        list = h2::rdp(obj, 0x18);
        e = ZRNAL2_Call20(list, it);
    } while (it[0] != 0u);
    return e;
}

} // namespace h2::impl
