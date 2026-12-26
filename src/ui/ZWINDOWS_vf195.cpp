// ZWINDOWS vtable slot 195 -- 0x004BE150 -- once (flag at +0x5F2 is set), call the virtual method at slot 25 (+0x64) of the object stored at
// g_pSysInterface+0x1704, then clear the flag.
//
//   uint32_t __thiscall ZWINDOWS_vf195(ZWINDOWS* this);   // RET; EAX: see below
//
// flag = this->byte[0x5F2];                                 // mov al,[esi+0x5f2]: only AL is written
// if (flag == 0) return (entryEax & 0xFFFFFF00) | 0;        // EAX keeps the caller's bits 8..31
// sys = [0x006A8C64];                                       // g_pSysInterface (global POINTER, used unchecked); EAX = sys at the call
// obj = sys->0x1704;                                        // ECX
// r = obj.vf25();                                           // call [edx+0x64], no stack argument; EAX = sys at the call
// this->byte[0x5F2] = 0;
// return r;                                                 // EAX = the callee's result
//
// Same callee-EAX situation as ZWINDOWS_vf194: the receiver's class is unknown and a callee may return without writing EAX, so the call goes through
// the naked thunk WinCallEax0 (ECX and EAX preloaded like the original). The caller's EAX comes in through EDX (entryEax).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZWINDOWS_vf195.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx  -- a __thiscall virtual method with NO stack argument (plain RET) that may return without writing EAX
__declspec(naked) uint32_t __stdcall WinCallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, dword ptr [esp + 4]
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        call edx
        ret  12
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    const void* const vt = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0)));
    return static_cast<uintptr_t>(h2::rd<uint32_t>(vt, slot * 4));
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINDOWS_vf195(void* self, uint32_t entryEax) {
    const uint32_t flag = h2::rd<uint8_t>(self, 0x5F2);                         // mov al,[esi+0x5f2]
    if (flag == 0) return (entryEax & 0xFFFFFF00u) | flag;
    void* const sys = h2::gp(0x006A8C64);                                       // mov eax,[0x6A8C64]: EAX = sys at the call
    void* const obj = h2::rdp(sys, 0x1704);                                     // mov ecx,[eax+0x1704]
    const uint32_t r = WinCallEax0(slotFn(obj, 25), ptrBits(obj), ptrBits(sys));  // mov edx,[ecx]; call [edx+0x64]
    h2::wr<uint8_t>(self, 0x5F2, 0);
    return r;
}

} // namespace h2::impl
