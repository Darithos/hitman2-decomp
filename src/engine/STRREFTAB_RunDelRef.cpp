// STRREFTAB_RunDelRef -- 0x005AFF00 -- reftab.cpp: take the item a reference points at (an iterator-like record a1), release it through the allocator, then remove the record.
//
//   uint32_t __thiscall STRREFTAB_RunDelRef(STRREFTAB* this, Ref* a1);         // RET 4; EAX = the result of the final call 0x005AE3B0 (slot-17 body of this class family)
//
// Ref layout read: a1[0] = chunk pointer, a1[4] = index, a1[8] = count; this[0x10] = size, this[0x18] = base.
// if ((int)a1[8] > 0) { d = this[0x18]; i = a1[4] - d; chunk = a1[0]; if ((int)i < 0) { i = this[0x10]; chunk = *(uint32_t*)chunk; i -= d; } item = chunk[0x10 + 4*i]; }
// else item = *(uint32_t*)this.vf24(a1);                              // slot 0x60 = 0x005AE4A0 RET 4; the original's EAX at the call = [this] (preload thunk)
// release(item): allocator = *(*(0x006643CC)) (the .rdata constant holds the ADDRESS 0x006A8C58; value read through it); non-null: alloc.vf3(item) (slot 3, one stack argument, RET 4;
//   original EAX at the call = item) else CRT free 0x005A0D12(item) (cdecl, `add esp,4`; EAX at the call = item). EAX after it is the callee's (possibly untouched) EAX.
// return callThis(0x005AE3B0, this, a1);                              // RET 4, original EAX at the call = the release result, so it is entered through a preload thunk
//
// Slots (vtables the base class stores 0x0063B438 / derived 0x0063B530; both agree): 24 = 0x005AE4A0 RET 4. Receiver family STRREFTAB: rule (m) not applied.
// Verified in the function lab (tests/lab/STRREFTAB_RunDelRef.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = self ; edx = vtable + slot*4 ; eax = eaxIn ; push arg ; call [edx]    (callee: __thiscall, one stack argument, RET 4)
__declspec(naked) uint32_t __cdecl RunDelRef_VCall1Eax(void* self, uint32_t slot, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        lea  edx, [edx + eax * 4]
        push dword ptr [esp + 12]
        mov  eax, [esp + 20]
        call dword ptr [edx]
        ret
    }
}
// push arg ; eax = eaxIn ; call fn ; add esp,4   (cdecl callee with one argument)
__declspec(naked) uint32_t __cdecl RunDelRef_Cdecl1Eax(uintptr_t fn, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        push dword ptr [esp + 8]
        mov  eax, [esp + 16]
        call edx
        add  esp, 4
        ret
    }
}
// ecx = self ; push arg ; eax = eaxIn ; call fn   (__thiscall callee with one stack argument, RET 4)
__declspec(naked) uint32_t __cdecl RunDelRef_This1Eax(uintptr_t fn, void* self, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, [esp + 20]
        call edx
        ret
    }
}
uint32_t RunDelRef_Release(uint32_t p) {
    void* const alloc = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC))));
    if (alloc != nullptr) return RunDelRef_VCall1Eax(alloc, 3, p, p);
    return RunDelRef_Cdecl1Eax(h2::resolveCall(0x005A0D12), p, p);
}
} // namespace

uint32_t __fastcall STRREFTAB_RunDelRef(void* self, void* /*edx*/, void* a1) {
    uint32_t item;
    if (static_cast<int32_t>(h2::rd<uint32_t>(a1, 8)) > 0) {
        const uint32_t d = h2::rd<uint32_t>(self, 0x18);
        uint32_t i = h2::rd<uint32_t>(a1, 4) - d;
        uint32_t chunk = h2::rd<uint32_t>(a1, 0);
        if (static_cast<int32_t>(i) < 0) {
            i = h2::rd<uint32_t>(self, 0x10);
            chunk = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(chunk)), 0);
            i -= d;
        }
        item = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(chunk + i * 4u)), 0x10);
    } else {
        const uint32_t r = RunDelRef_VCall1Eax(self, 24, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), h2::rd<uint32_t>(self, 0));
        item = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 0);
    }
    const uint32_t eax = RunDelRef_Release(item);
    return RunDelRef_This1Eax(h2::resolveCall(0x005AE3B0), self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), eax);
}

} // namespace h2::impl
