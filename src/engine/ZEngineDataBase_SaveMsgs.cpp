// ZEngineDataBase::SaveMsgs -- 0x00420B80 -- write the 0x402 message value dwords at this+0xC37 to a save stream.
//
//   uint32_t __thiscall ZEngineDataBase_SaveMsgs(ZEngineDataBase* this, ZSaveGame* stream);     // RET 4; EAX = see below
//
// stream.vf2(4);                                            // `mov eax,[edi]; push 4; mov ecx,edi; call [eax+8]`: __thiscall, 1 stack argument (RET 4), result kept in EAX
// for (i = 0; i < 0x402; ++i)                               // dwords at this+0xC37 + 4*i (an odd offset: unaligned reads, re-read each iteration)
//     r = 0x0042BF00(stream, this->0xC37[i]);               // __thiscall (ECX = stream), 1 stack argument, RET 4
//
// EAX AT THE RET (callee-EAX): the result of the LAST call of 0x0042BF00; its entry EAX is the previous call's result and, for the first iteration, the result of the vf2 call (whose own
// entry EAX is the stream's vtable pointer, `mov eax,[edi]`). Either callee could return without writing EAX, so the original's EAX chain is reproduced with naked thunks (ECX/EAX preloaded
// like the original); the lab mocks are naked pass-throughs that return their entry EAX half of the time. EDX at the vf2 call is the caller's EDX (passed in unchanged).
// The loop reads this+0xC37.. through `esi`, which advances by 4 each time; nothing in the loop writes `this`, so the order of reads is irrelevant to the mocks.
// No globals. The loop is single-stepped 0x402 times per traced case: the lab test traces only the first cases (see the test header).
// Verified in the function lab (tests/lab/ZEngineDataBase_SaveMsgs.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; push a1 ; call fn      (__thiscall virtual method with ONE stack argument, RET 4; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall SaveMsgs_VCall1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    __asm {
        push dword ptr [esp + 20]       // a1
        mov  ecx, [esp + 12]            // ecxv
        mov  edx, [esp + 20]            // edxv
        mov  eax, [esp + 16]            // eaxIn
        call dword ptr [esp + 8]        // fn
        ret  20
    }
}
// ecx = ecxv ; eax = eaxIn ; push a1 ; call fn      (original __thiscall callee with ONE stack argument, RET 4; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall SaveMsgs_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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

uint32_t __fastcall ZEngineDataBase_SaveMsgs(void* self, void* edx, void* stream) {
    const uint32_t vt = h2::rd<uint32_t>(stream, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 8);
    uint32_t eax = SaveMsgs_VCall1(fn, bits(stream), vt, bits(edx), 4u);
    for (uint32_t i = 0; i < 0x402; ++i)
        eax = SaveMsgs_Call1(h2::resolveCall(0x0042BF00), bits(stream), eax, h2::rd<uint32_t>(self, 0xC37 + 4u * i));
    return eax;
}

} // namespace h2::impl
