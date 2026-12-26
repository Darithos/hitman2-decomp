// CMsgForward_Init -- 0x00488000 -- initialiser of a message-forward event (action.cpp): reads its target reference from a script stream.
//
//   uint32_t __thiscall CMsgForward_Init(void* this, uint32_t a1 /*unused*/, void* stream);   // RET 8; the first stack argument is never read, the second is the stream
//   (reimplementation: __fastcall(self, entryEax, a1, stream); the original returns the caller's EAX through the slot-9 call, see below)
//
// if (!([this+0x08] & 2)) {
//     id = 0x005C1430(stream);                               // __thiscall, no stack arg (RET 0): reads one value from the stream, writes all of EAX
//     [this+0x72] = id;
//     r = 0x00424330([g_pSysInterface+0x98], id);            // __thiscall, 1 stack arg; EAX = g_pSysInterface at the call; only its result matters as EAX at the next call
//     return 0x005C1530(stream) with EAX = r on entry;        // __thiscall, no stack arg, writes ONLY AX (`mov ax,dx`) on every path: word [this+0x76] = AX, EAX = (r-derived upper bits) | AX
// } else {
//     obj = [this+0x6E];
//     v = obj->vf[0x24/4 = 9]();                              // no stack arg, EAX at the call = the CALLER's EAX on entry (nothing before the call writes EAX)
//     r = 0x00424310([g_pSysInterface+0x98], v);              // __thiscall, 1 stack arg, EAX at the call = g_pSysInterface
//     [this+0x72] = r;  word [this+0x76] = 0;
//     return r;
// }
// Callee-EAX: 0x005C1530 writes only AX (read from its asm), 0x00424310 is `mov ecx,[ecx+4] ; jmp 0x004283E0`, slot 9 is unknown: every one of those goes through a naked preload thunk.
// Slot 9: the receiver is the object loaded from this+0x6E, class unknown; the slot is only the call displacement.
// Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked), read once per call that needs it (path A once, path B once: EAX = the pointer, ECX = [ptr+0x98]).
// Verified in tests/lab/CMsgForward_Init.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl CMI_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x24]
__declspec(naked) uint32_t __stdcall CMI_Call9(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x24]
        ret  8
    }
}
// target(ecx, eaxIn) with no stack argument: EDX = resolved target, ECX = ecx, EAX = eaxIn
__declspec(naked) uint32_t __stdcall CMI_Call0(uintptr_t /*target*/, void* /*ecx*/, uint32_t /*eaxIn*/) {
    __asm {
        push dword ptr [esp + 4]
        call CMI_Resolve
        add  esp, 4
        mov  edx, eax
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// target(ecx, arg) with one stack argument, EAX = eaxIn
__declspec(naked) uint32_t __stdcall CMI_Call1(uintptr_t /*target*/, void* /*ecx*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 4]
        call CMI_Resolve
        add  esp, 4
        mov  edx, eax
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall CMsgForward_Init(void* self, uint32_t entryEax, uint32_t /*a1*/, void* stream) {
    if ((h2::rd<uint8_t>(self, 0x08) & 2) == 0) {
        const uint32_t id = h2::callThis<uint32_t>(0x005C1430, stream);
        h2::wr<uint32_t>(self, 0x72, id);
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x00424330, engine, id);
        const uint32_t eax = CMI_Call0(0x005C1530, stream, r);
        h2::wr<uint16_t>(self, 0x76, static_cast<uint16_t>(eax));
        return eax;
    }
    void* const obj = h2::rdp(self, 0x6E);
    const uint32_t v = CMI_Call9(obj, entryEax);
    const void* const sysObj = h2::gp(0x006A8C64);
    const uint32_t sysPtr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sysObj));
    const void* const engine = h2::rdp(sysObj, 0x98);
    const uint32_t r = CMI_Call1(0x00424310, const_cast<void*>(engine), sysPtr, v);
    h2::wr<uint32_t>(self, 0x72, r);
    h2::wr<uint16_t>(self, 0x76, 0);
    return r;
}

} // namespace h2::impl
