// ZEngineDataBase::LoadSoundGraph -- 0x004200A0 -- load the sound graph into a freshly allocated buffer and hand it to the sound object at g_pSysInterface+0x189C, bracketed by an allocator mark.
//
//   uint32_t __thiscall ZEngineDataBase_LoadSoundGraph(ZEngineDataBase* this);        // plain RET; callers can read EAX (see below)
//
// sys = [0x006A8C64];                                         // g_pSysInterface (global POINTER, used unchecked; read again later)
// if (sys->0x189C == 0) return sys;                            // EAX = the system-interface pointer (loaded at the entry)
// mark = [0x006A8C58]->vf17(0x7777);                          // the allocator object (global POINTER); vtable +0x44, 1 stack arg
// n = 0x0041E1F0(this);                                       // GetSoundGraphSize, __thiscall (ECX unused), plain RET (writes the whole EAX)
// if (n <= 0 /*signed*/) return n;                            // EAX = n
// buf = 0x004DFA10(n);                                        // __cdecl, 1 arg (allocation)
// 0x0041E280(this, buf, n);                                   // GetSoundGraphData, __thiscall, 2 stack args, RET 8; result dead
// [0x006A8C64]->0x189C->vf36(buf, n);                         // vtable +0x90, 2 stack args; result dead (overwritten below)
// return [0x006A8C58]->vf17(mark);                            // the allocator object read again; EAX = the result of that call
//
// EAX AT THE RET (callee-EAX): the first exit returns the sys pointer, the second 0x0041E1F0's result (a full write, `mov eax,esi`). Otherwise EAX is the result of the last vtable +0x44 call on an
// object of unknown class that may return without writing EAX: the original calls it with EAX = the object's vtable pointer (`mov eax,[ecx]`). The first vtable +0x44 call (result kept as `mark`) is
// called with EAX = the SYSTEM-INTERFACE POINTER (the entry `mov eax,[g]` is never overwritten before it). Both go through a naked thunk that preloads ECX and EAX like the original.
// Original frame: no locals. Global reads: 0x006A8C64 (pointer, 2 reads), 0x006A8C58 (pointer, 2 reads). Verified in the function lab (tests/lab/ZEngineDataBase_LoadSoundGraph.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZEngineDataBase_LoadSoundGraph_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZEngineDataBase_LoadSoundGraph(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t sysBits = ptrBits(sys);
    if (h2::rd<uint32_t>(sys, 0x189C) == 0) return sysBits;
    void* const alloc = h2::gp(0x006A8C58);
    const uint32_t mark = ZEngineDataBase_LoadSoundGraph_CallEax1(slotFn(alloc, 17), ptrBits(alloc), sysBits, 0x7777u);
    const uint32_t n = h2::callThis<uint32_t>(0x0041E1F0, self);
    if (static_cast<int32_t>(n) <= 0) return n;
    const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, n);
    h2::callThis<uint32_t>(0x0041E280, self, buf, n);
    void* const sys2 = h2::gp(0x006A8C64);
    void* const snd = h2::rdp(sys2, 0x189C);
    h2::vcall<uint32_t>(snd, 36, buf, n);
    void* const alloc2 = h2::gp(0x006A8C58);
    return ZEngineDataBase_LoadSoundGraph_CallEax1(slotFn(alloc2, 17), ptrBits(alloc2), h2::rd<uint32_t>(alloc2, 0), mark);
}

} // namespace h2::impl
