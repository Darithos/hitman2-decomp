// ZEngineDataBase::LoadBoundTrees -- 0x0041FFF0 -- load the bound-tree data into the buffer at this+0xAE8 (size at this+0xAE4), bracketed by a push / pop of the allocator mark.
//
//   uint32_t __thiscall ZEngineDataBase_LoadBoundTrees(ZEngineDataBase* this);        // plain RET; callers can read EAX (see below)
//
// al = [0x006A8C58];                                          // the allocator object (global POINTER, used unchecked, read again at the end)
// mark = al->vf17(0x00FF8080);                                // vtable +0x44, 1 stack arg
// if (this->0xAE4 == 0) {
//     n = 0x0041D590(this);                                   // GetTreesSize, __thiscall (ECX unused), plain RET; EAX = the size (writes the whole EAX)
//     this->0xAE4 = n;
//     if (n == 0 || n == 0xFFFFFFFF) { this->0xAE4 = 0; return n; }
// }
// if (this->0xAE8 == 0) {
//     buf = 0x004DFA10(this->0xAE4);                           // __cdecl, 1 arg (allocation)
//     this->0xAE8 = buf;                                       // (this->0xAE4 is re-read for the next call)
//     0x0041D620(this, buf, this->0xAE4);                      // GetTreesData, __thiscall, 2 stack args, RET 8; its result is dead
// }
// return [0x006A8C58]->vf17(mark);                             // the allocator object read again; EAX = the result of that call
//
// EAX AT THE RET (callee-EAX): the early exit returns 0x0041D590's EAX (0 or -1, written completely: `mov eax,esi`). Otherwise EAX is the result of the last vtable +0x44 call on an object of
// unknown class that may return without writing EAX: the original calls it with EAX = the object's vtable pointer (`mov eax,[ecx]`), so both vtable +0x44 calls (the first one's result is
// kept as `mark`, i.e. also visible) go through a naked thunk that preloads ECX and EAX like the original.
// Original frame: no locals. Global read: 0x006A8C58 (pointer, 2 reads). Verified in the function lab (tests/lab/ZEngineDataBase_LoadBoundTrees.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZEngineDataBase_LoadBoundTrees_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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

uint32_t __fastcall ZEngineDataBase_LoadBoundTrees(void* self, void* /*edx*/) {
    void* const alloc = h2::gp(0x006A8C58);
    const uint32_t mark = ZEngineDataBase_LoadBoundTrees_CallEax1(slotFn(alloc, 17), ptrBits(alloc), h2::rd<uint32_t>(alloc, 0), 0x00FF8080u);
    if (h2::rd<uint32_t>(self, 0xAE4) == 0) {
        const uint32_t n = h2::callThis<uint32_t>(0x0041D590, self);
        h2::wr<uint32_t>(self, 0xAE4, n);
        if (n == 0 || n == 0xFFFFFFFFu) {
            h2::wr<uint32_t>(self, 0xAE4, 0u);
            return n;
        }
    }
    if (h2::rd<uint32_t>(self, 0xAE8) == 0) {
        const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, h2::rd<uint32_t>(self, 0xAE4));
        const uint32_t n = h2::rd<uint32_t>(self, 0xAE4);
        h2::wr<uint32_t>(self, 0xAE8, buf);
        h2::callThis<uint32_t>(0x0041D620, self, buf, n);
    }
    void* const alloc2 = h2::gp(0x006A8C58);
    return ZEngineDataBase_LoadBoundTrees_CallEax1(slotFn(alloc2, 17), ptrBits(alloc2), h2::rd<uint32_t>(alloc2, 0), mark);
}

} // namespace h2::impl
