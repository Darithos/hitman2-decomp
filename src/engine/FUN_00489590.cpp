// FUN_00489590 -- 0x00489590 -- registers an action-event object in the controller's list (action.cpp) and activates it.
//
//   uint32_t __thiscall FUN_00489590(void* this);            // plain RET, no stack argument; EAX = the result of 0x0048A680 in full
//
// list = 0x00489E80(this);                                   // __thiscall, no stack arg; verified FUN_00489e80, returns a pointer to {count, items[...]} in full EAX
// eax  = [list] + 1;
// if (eax > 0x20) {                                          // `cmp eax,0x20 ; jbe`: unsigned
//     h = [0x006A8C88];                                      // null-handler pattern: `test eax,eax ; je int3 ; call eax ; jmp live`
//     if (h != 0) eax = h();                                 // no args; EAX at the call = h; the result stays in EAX
//     else int3;                                             // NOT driven by the lab (the INT3 at 0x004895B0 is the one uncovered byte); on resume EAX = 0
// }
// cnt = [list]; [list + 4 + cnt*4] = this; [list] += 1;       // [list] re-read for the increment
// al = byte [this+0x88];  eax = (eax & 0xFFFFFF00) | al;      // `mov al,[edi+0x88]` only writes AL
// if (al != 0) {
//     obj = 0x00488BD0(ECX = (cnt & 0xFFFFFF00) | 1 /* `mov cl,1` after `mov ecx,[esi]` */, EAX = eax);   // no stack arg (RET 0); result = an object
//     eax = obj->vf[0x84/4 = 33](this);                       // 1 stack arg, EAX at the call = obj; result stays in EAX
// }
// return 0x0048A680(this, 1) with EAX = eax on entry;         // __thiscall, RET 4. It returns with only AL written on its early path (read from its asm): EAX = that call's result
// Callee-EAX: every call whose EAX reaches the end goes through a naked preload thunk (handler, 0x00488BD0, slot 33, 0x0048A680). The call targets 0x00488BD0 / 0x0048A680 are resolved through h2::resolveCall.
// Slot 33: only the call displacement; the receiver (result of 0x00488BD0) is of unknown class.
// Global read: 0x006A8C88 (function pointer, read once). Verified in tests/lab/FUN_00489590.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F9590_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// mov eax,h ; call eax
__declspec(naked) uint32_t __stdcall F9590_CallH(uint32_t /*h*/) {
    __asm {
        mov  eax, [esp + 4]
        call eax
        ret  4
    }
}
// target(ecx, eaxIn), no stack argument
__declspec(naked) uint32_t __stdcall F9590_Call0(uintptr_t /*target*/, uint32_t /*ecx*/, uint32_t /*eaxIn*/) {
    __asm {
        push dword ptr [esp + 4]
        call F9590_Resolve
        add  esp, 4
        mov  edx, eax
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// target(ecx, arg), one stack argument
__declspec(naked) uint32_t __stdcall F9590_Call1(uintptr_t /*target*/, uint32_t /*ecx*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 4]
        call F9590_Resolve
        add  esp, 4
        mov  edx, eax
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// mov ecx,obj ; mov eax,obj ; mov edx,[ecx] ; push this ; call [edx+0x84]
__declspec(naked) uint32_t __stdcall F9590_Vcall33(uint32_t /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x84]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00489590(void* self, void* /*edx*/) {
    void* const list = h2::callThis<void*>(0x00489E80, self);
    uint32_t eax = h2::rd<uint32_t>(list, 0) + 1u;
    if (eax > 0x20u) {
        const uint32_t h = h2::g<uint32_t>(0x006A8C88);
        if (h != 0u) {
            eax = F9590_CallH(h);
        } else {
            __debugbreak();                                   // the original's INT3 (not driven by the lab); EAX = 0 afterwards
            eax = 0u;
        }
    }
    const uint32_t cnt = h2::rd<uint32_t>(list, 0);
    h2::wr<uint32_t>(list, 4u + cnt * 4u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::wr<uint32_t>(list, 0, h2::rd<uint32_t>(list, 0) + 1u);
    const uint8_t al = h2::rd<uint8_t>(self, 0x88);
    eax = (eax & 0xFFFFFF00u) | al;
    if (al != 0) {
        const uint32_t obj = F9590_Call0(0x00488BD0, (cnt & 0xFFFFFF00u) | 1u, eax);
        eax = F9590_Vcall33(obj, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    }
    return F9590_Call1(0x0048A680, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), eax, 1u);
}

} // namespace h2::impl
