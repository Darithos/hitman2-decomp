// ZCAMERA vtable slot 156 -- 0x00435490 -- store the (truncated) float argument in this+0x48, then tell every object of the camera-listener chain at g_pSysInterface+0x170C about it.
//
//   uint32_t __thiscall ZCAMERA_vf156(ZCAMERA* this, float v);      // RET 4; EAX = see below
//
// x87: FLD m32 [v]  (the float argument goes onto ST0)  ; call __ftol 0x005A145C (register call: FISTP truncating, EAX = low dword of the result, ST0 popped)
// [this+0x48] = EAX;                                                // the integer part
// sys = [0x006A8C64];  node = [sys+0x170C];                         // g_pSysInterface (global POINTER, used unchecked); head of a singly linked chain (next = [node+8])
// if (node == 0) return sys;                                        // EAX = the g_pSysInterface value
// do {
//     r = node->vf36(this);                                         // vtable +0x90, __thiscall, 1 stack arg (RET 4); bool in AL
//     if (AL(r)) node->vf37(this, v /*the float's BITS: `mov ebx,[esp+0x10]`, a plain dword copy*/);     // vtable +0x94, 2 stack args (RET 8); the vtable is RE-READ (`mov eax,[esi]`)
//     node = [node+8];                                              // read AFTER the calls
// } while (node);
// return EAX;                                                       // see below
//
// EAX AT THE RET: the EAX the last executed callee left. The EAX chain is: sys (value of the global) -> vf36(entry EAX = sys, or the previous iteration's EAX) -> [if AL] `mov eax,[node]` (the vtable
// pointer) -> vf37 (entry EAX = that vtable pointer) -> next iteration. The callees are virtual methods of unknown classes (pointers loaded from memory) that may return without writing EAX / write
// only AL, so both calls go through naked thunks that preload ECX and EAX like the original; the lab mocks sometimes return their entry EAX unchanged or only write AL.
// ST0/x87: the FLD+__ftol pair is executed by the same instructions in a naked helper (a signalling NaN raises the same flags, the same FPU stack slot is popped); the lab compares the x87 status word.
// Calling-convention facts INFERRED (not read): both virtual targets pop 1 / 2 stack arguments (the caller does no `add esp`).
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZCAMERA_vf156.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fld dword [bits] ; call fnFtol   -- EAX = the low dword of __ftol(float)
__declspec(naked) uint32_t __stdcall ZCAMERA_vf156_Ftol(uintptr_t fnFtol, uint32_t bits) {
    __asm {
        fld  dword ptr [esp + 8]
        mov  eax, [esp + 4]
        call eax
        ret  8
    }
}
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- ONE stack argument (RET 4)
__declspec(naked) uint32_t __stdcall ZCAMERA_vf156_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- TWO stack arguments (RET 8)
__declspec(naked) uint32_t __stdcall ZCAMERA_vf156_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
const void* bitsPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
uint32_t slotFn(const void* obj, unsigned slot) { return h2::rd<uint32_t>(h2::rdp(obj, 0), slot * 4); }
} // namespace

uint32_t __fastcall ZCAMERA_vf156(void* self, void* /*edx*/, uint32_t vBits) {
    const uint32_t truncated = ZCAMERA_vf156_Ftol(h2::resolveCall(0x005A145C), vBits);
    h2::wr<uint32_t>(self, 0x48, truncated);
    uint32_t eax = ptrBits(h2::gp(0x006A8C64));
    const void* node = h2::rdp(bitsPtr(eax), 0x170C);
    if (node == nullptr) return eax;
    do {
        eax = ZCAMERA_vf156_CallEax1(slotFn(node, 36), ptrBits(node), eax, ptrBits(self));
        if ((eax & 0xFFu) != 0) {
            eax = h2::rd<uint32_t>(node, 0);                                    // mov eax,[esi]: the vtable pointer is EAX at the call
            eax = ZCAMERA_vf156_CallEax2(slotFn(node, 37), ptrBits(node), eax, ptrBits(self), vBits);
        }
        node = h2::rdp(node, 8);
    } while (node != nullptr);
    return eax;
}

} // namespace h2::impl
