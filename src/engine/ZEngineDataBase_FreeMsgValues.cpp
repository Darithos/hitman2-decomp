// ZEngineDataBase::FreeMsgValues -- 0x00420B20 -- release the 0x402 message value slots at this+0xC37 and the object at this+0x1C3F.
//
//   uint32_t __thiscall ZEngineDataBase_FreeMsgValues(ZEngineDataBase* this);     // RET, no stack arguments; EAX = see below
//
// for (i = 0; i < 0x402; ++i) {                             // dwords at this+0xC37 + 4*i (an odd offset: unaligned accesses)
//     v = this->0xC37[i];
//     if (v != 0) { 0x004141A0([0x006A8C64] /*ECX: the global's VALUE, not dereferenced here*/, v);  this->0xC37[i] = 0; }     // __thiscall, 1 stack argument, RET 4
// }
// obj = this->0x1C3F;
// if (obj != 0) { obj.vf1(1); this->0x1C3F = 0; }           // `mov eax,[ecx]; push 1; call [eax+4]`: scalar-deleting destructor, RET 4
// this->0x1C43 = 0;
//
// EAX AT THE RET (callee-EAX): the last EAX write is the result of the last call that ran, or, when none ran on that path, a plain load: after the loop EAX is the last slot value (`mov eax,[esi]`)
// or the result of 0x004141A0 when that slot was non-zero (its entry EAX is the slot value); when this->0x1C3F is set it is the destructor's result (entry EAX = its vtable pointer). Both callees
// may return without writing EAX (the destructor is a virtual method of an unknown class), so they go through naked thunks that preload ECX/EAX like the original; the lab mocks are naked
// pass-throughs that return their entry EAX half of the time.
// Global read: 0x006A8C64 (read as a plain value, only when a slot is non-zero, once per call of 0x004141A0; the test declares it as a random global). The loop is single-stepped 0x402 times
// per traced case, so the lab test runs fewer cases than usual.
// Verified in the function lab (tests/lab/ZEngineDataBase_FreeMsgValues.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; push a1 ; call fn      (original __thiscall callee with ONE stack argument, RET 4; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall FreeMsgValues_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_FreeMsgValues(void* self, void* /*edx*/) {
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 0x402; ++i) {
        const uintptr_t off = 0xC37 + 4u * i;
        eax = h2::rd<uint32_t>(self, off);
        if (eax != 0) {
            const uint32_t ecx = h2::g<uint32_t>(0x006A8C64);
            eax = FreeMsgValues_Call1(h2::resolveCall(0x004141A0), ecx, eax, eax);
            h2::wr<uint32_t>(self, off, 0u);
        }
    }
    void* const obj = h2::rdp(self, 0x1C3F);
    if (obj != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);
        eax = FreeMsgValues_Call1(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 4), bits(obj), vt, 1u);
        h2::wr<uint32_t>(self, 0x1C3F, 0u);
    }
    h2::wr<uint32_t>(self, 0x1C43, 0u);
    return eax;
}

} // namespace h2::impl
