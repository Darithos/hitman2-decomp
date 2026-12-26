// CCutSequenceList_AddEvent -- 0x004909F0 -- add a cut-sequence event to the list's sorted ref table: sort key = the event's frame number (slot 33, GetFrameNr) converted to float.
// Vtable slot 11 of CCutSequenceList (0x0064BE0C); no direct caller.
//
//   uint32_t __thiscall CCutSequenceList_AddEvent(void* this, void* event);   // RET 4; EAX = the result of the sorted-table call, in full
//
//   t = [this+0xD4];                                     // `mov ebx,[ecx+0xd4]`: the vtable pointer of the sub-object embedded at this+0xD4 (the sorted ref table), read BEFORE the first call
//   f = event.vf33();                                    // `call [eax+0x84]`: GetFrameNr, __thiscall, NO stack argument (plain RET)
//   return t[0x80/4](this + 0xD4, event, (float)(int32)f, 0);   // `call [ebx+0x80]` = LINKSORTREFTAB::AddSort(ref, key, 0): __thiscall, THREE stack arguments, RET 12
//
// THE `push 0` BELONGS TO THE SECOND CALL. The original pushes the 0 FIRST (it is AddSort's last argument), then calls GetFrameNr (which takes no argument and leaves the 0 on the stack),
// then pushes the float slot and the event pointer on top of it. Read naively (`push 0 ; call [eax+0x84]`) this looks like GetFrameNr(0) + AddSort(event, f); the stack balance of the
// whole function (`ret 4` after the two pops of the saved registers) and the PS2 twin (`AddSort(this+0xfc, ref, (float)GetFrameNr(), 0)`) fix the true shape: slot 33 pops nothing
// (0x00494A50 `mov eax,[ecx+0x72] ; ret`, the same in all nine event vtables), slot 32 of the sub-object pops 12.
// The int is converted with FILD / FSTP float (round to nearest even, same as the C++ cast). The FILD source is the argument slot of the original (it overwrites its own argument
// with the result of slot 33), which nothing outside can observe.
// EAX: the original returns what the AddSort call returns, and EAX at that call is the GetFrameNr result (nothing writes EAX in between). A callee that returns without writing EAX
// (callee-EAX rule) hands that value back, so the call goes through a naked thunk that loads ECX, EAX = the GetFrameNr result and the three stack arguments.
// Verified in the function lab (tests/lab/CCutSequenceList_AddEvent.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a3 ; push a2 ; push a1 ; call fn   -- a __thiscall callee with THREE stack arguments (RET 12) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CCutSequenceList_AddEvent_CallThisEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]       // a3
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1
        mov  edx, [esp + 16]            // fn
        mov  ecx, [esp + 20]            // ecxv
        mov  eax, [esp + 24]            // eaxIn
        call edx
        ret  24
    }
}
} // namespace

uint32_t __fastcall CCutSequenceList_AddEvent(void* self, void* /*edx*/, void* event) {
    void* const sub = static_cast<uint8_t*>(self) + 0xD4;
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0xD4)));
    const uint32_t frame = h2::vcall<uint32_t>(event, 0x84 / 4);
    const float key = static_cast<float>(static_cast<int32_t>(frame));
    uint32_t keyBits;
    std::memcpy(&keyBits, &key, sizeof keyBits);
    return CCutSequenceList_AddEvent_CallThisEax3(reinterpret_cast<uintptr_t>(vt[0x80 / 4]), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sub)), frame,
                                                  static_cast<uint32_t>(reinterpret_cast<uintptr_t>(event)), keyBits, 0u);
}

} // namespace h2::impl
