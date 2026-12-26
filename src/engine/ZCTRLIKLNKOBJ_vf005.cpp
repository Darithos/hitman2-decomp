// ZCTRLIKLNKOBJ vtable slot 5 -- 0x0046F770 -- save: run the base save 0x004701D0, and when it reports success append this object's three extra fields to the stream.
//
//   uint32_t __thiscall ZCTRLIKLNKOBJ_vf005(ZCTRLIKLNKOBJ* this, ZSaveGame* stream);       // RET 4; EAX = see below
//
// r = 0x004701D0(this, stream)                       (__thiscall, RET 4; only AL is tested)
// if (AL(r) == 0) return r;                          (EAX = the callee's EAX, in full)
// stream.vf4(this + 0x1F9, 4);                       (vtable slot 4 = [vtable+0x10], 2 stack args: write 4 raw bytes from the unaligned address this+0x1F9)
// 0x0042BDC0(stream, this->0x1FD);                   (operator<<(int), __thiscall RET 4; the dword is read AFTER the vf4 call)
// r2 = 0x0042BDC0(stream, this->0x201);              (the dword is read AFTER the previous call)
// return (r2 & 0xFFFFFF00) | 1;                      (`mov al,1`: only AL is written, the upper bytes are 0x0042BDC0's EAX = `mov eax,esi` = the stream pointer)
//
// EAX AT THE RET: success -> (stream & 0xFFFFFF00) | 1 as computed above from the last call's result (0x0042BDC0 always writes all of EAX). Failure (AL == 0) -> the EAX that
// 0x004701D0 leaves, UNCHANGED. 0x004701D0 has paths that do not write EAX itself (it is `call 0x0047C0E0; test al,al; jne; ret 4` on the early exit, and its success exits only
// write AL), and the EAX it starts with is this function's entry EAX (nothing writes EAX between the entry and the call). A C++ call cannot choose EAX, so the callee is called through
// a naked preload thunk (CallThisEax1) that loads ECX and EAX (= `entryEax`, the caller's EAX; the hook stub copies it into EDX for functions whose 2nd parameter is so named).
// Verified in the function lab (tests/lab/ZCTRLIKLNKOBJ_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- for an original __thiscall callee with ONE stack argument (RET 4) that may return without writing all of EAX.
__declspec(naked) uint32_t __stdcall ZCTRLIKLNKOBJ_vf005_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZCTRLIKLNKOBJ_vf005(void* self, uint32_t entryEax, void* stream) {
    const uint32_t r = ZCTRLIKLNKOBJ_vf005_CallThisEax1(h2::resolveCall(0x004701D0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax,
                                                         static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)));
    if ((r & 0xFFu) == 0u) return r;
    h2::vcall<void>(stream, 4, static_cast<uint8_t*>(self) + 0x1F9, 4u);
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1FD));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x201));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
