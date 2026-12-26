// FUN_00531eb0 -- 0x00531EB0 -- inline sysmemnew.h (SAVE-side serializer of a gui / list object): writes the fields of this to the stream a1, then every element of the list at this+0x158, then a 16-byte block.
//
//   uint32_t __thiscall FUN_00531eb0(void* this, void* a1);   // RET 4; a1 = the stream; ECX = this, EDX not read, entry EAX not read
//
//   r = 0x0054C7E0(this, a1)   (thiscall, RET 4: the base class save; AL = ok)       if (AL == 0) return r (callee's full EAX)
//   0x0042C0B0(a1, [this+0xA4 / 0xA8 / 0x22C / 0x230])   (thiscall on the stream, RET 4, one dword by value) x4
//   0x0042BDC0(a1, [this+0x24C / 0x250 / 0x254 / 0x258 / 0x25C / 0x264])   (RET 4) x6        0x0042BE00(a1, byte [this+0x279])   (RET 4)        0x0042BFF0(a1, this+0x180)   (RET 4, an address)
//   L = this+0x158 (a list object);   L->vf18(&cur)  (+0x48, 1 arg)  ;  e = L->vf20(&cur)  (+0x50, 1 arg)  [EAX = &cur at both calls]
//   while (cur[0] != 0) { o = 0x0040D7D0(e) (thiscall, RET 0: the element's object) ; 0x00531550(o, a1) (thiscall, RET 4: element save) ; e = L->vf20(&cur) }
//   r = a1->vf4(this+0x268, 0x10)  (+0x10, 2 args: the 16-byte block)         return (EAX with AL = 1)
//
// EAX AT THE RET: AL = 1 over the EAX the stream's slot 4 call leaves (`mov al,1` after it); early exit: the full EAX of 0x0054C7E0.
// WHY thunks: the original enters every virtual call with a defined EAX: vf20 with EAX = &cur (lea eax,[esp+0xC]), the stream's slot 4 with EAX = the last vf20 result (callee-EAX rule: a callee that returns without writing EAX hands
// that value back, and it ends up in the high 24 bits of our EAX). The three EAX-sensitive calls go through a preload thunk (CallV1 / CallV2); the frame local cur[3] has the original's 0xC bytes (R2).
// `lea ebx,[edi+0x158] ; test ebx,ebx` is dead (this+0x158 is 0 only for this = 0xFFFFFEA8): when it were 0 the EAX at the slot 4 call would be the 0x0042BFF0 result; kept for fidelity.
// Slots 4 (stream) / 18 / 20 (list): receiver unknown; pops 2 / 1 / 1 (the original reads [esp+0xC] after the list calls and balances its frame only with those RET counts).
// Verified in the function lab (tests/lab/FUN_00531eb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push arg ; call edx    -- virtual / direct thiscall with ONE stack argument, EAX preloaded.
__declspec(naked) uint32_t __stdcall FUN_00531eb0_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call edx
        ret  16
    }
}
// same with TWO stack arguments (a1 pushed last = first on the stack)
__declspec(naked) uint32_t __stdcall FUN_00531eb0_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t arg1, uint32_t arg2, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 20]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call edx
        ret  20
    }
}
inline uintptr_t FUN_00531eb0_slot(void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), 4 * slot));
}
inline uint32_t FUN_00531eb0_u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_00531eb0(void* self, void* /*edx*/, void* a1) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x0054C7E0, self, a1);
    if ((r0 & 0xFFu) == 0) return r0;
    h2::callThis<uint32_t>(0x0042C0B0, a1, h2::rd<uint32_t>(self, 0xA4));
    h2::callThis<uint32_t>(0x0042C0B0, a1, h2::rd<uint32_t>(self, 0xA8));
    h2::callThis<uint32_t>(0x0042C0B0, a1, h2::rd<uint32_t>(self, 0x22C));
    h2::callThis<uint32_t>(0x0042C0B0, a1, h2::rd<uint32_t>(self, 0x230));
    h2::callThis<uint32_t>(0x0042BDC0, a1, h2::rd<uint32_t>(self, 0x24C));
    h2::callThis<uint32_t>(0x0042BDC0, a1, h2::rd<uint32_t>(self, 0x250));
    h2::callThis<uint32_t>(0x0042BDC0, a1, h2::rd<uint32_t>(self, 0x254));
    h2::callThis<uint32_t>(0x0042BDC0, a1, h2::rd<uint32_t>(self, 0x258));
    h2::callThis<uint32_t>(0x0042BDC0, a1, h2::rd<uint32_t>(self, 0x25C));
    h2::callThis<uint32_t>(0x0042BDC0, a1, h2::rd<uint32_t>(self, 0x264));
    h2::callThis<uint32_t>(0x0042BE00, a1, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x279)));
    const uint32_t r42bff0 = h2::callThis<uint32_t>(0x0042BFF0, a1, FUN_00531eb0_u32(static_cast<uint8_t*>(self) + 0x180));
    uint32_t eax = r42bff0;                                              // EAX after the last direct call before the list walk
    void* const list = static_cast<uint8_t*>(self) + 0x158;
    if (list != nullptr) {
        uint32_t cur[3];                                                 // the original's 0xC-byte frame local at [esp+0xC]
        const uint32_t pcur = FUN_00531eb0_u32(cur);
        FUN_00531eb0_CallV1(FUN_00531eb0_slot(list, 18), FUN_00531eb0_u32(list), pcur, h2::rd<uint32_t>(list, 0));   // EAX = [ebx] (vtable) at this call; the result is unused
        eax = FUN_00531eb0_CallV1(FUN_00531eb0_slot(list, 20), FUN_00531eb0_u32(list), pcur, pcur);               // EAX = &cur
        while (cur[0] != 0) {
            const uint32_t o = h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(eax)));
            h2::callThis<uint32_t>(0x00531550, reinterpret_cast<void*>(static_cast<uintptr_t>(o)), FUN_00531eb0_u32(a1));
            eax = FUN_00531eb0_CallV1(FUN_00531eb0_slot(list, 20), FUN_00531eb0_u32(list), pcur, pcur);
        }
    }
    const uint32_t r = FUN_00531eb0_CallV2(FUN_00531eb0_slot(a1, 4), FUN_00531eb0_u32(a1), FUN_00531eb0_u32(static_cast<uint8_t*>(self) + 0x268), 0x10u, eax);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
