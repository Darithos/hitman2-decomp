// ZEngineDataBase::CreateBoundTrees -- 0x0041FEB0 -- walk the scene's geometry list, let every flagged object append its bound tree to the buffer at this+0xAE8, then flush the result.
//
//   uint32_t __thiscall ZEngineDataBase_CreateBoundTrees(ZEngineDataBase* this);       // plain RET; callers can read EAX (see below)
//
// alloc = [0x006A8C58];  mark = alloc->vf17(0x00FF8080);                    // allocator object (global POINTER, used unchecked); vtable +0x44, 1 stack arg; mark is kept in a local
// p = this->0xAE8;                                                          // the output buffer
// sceneList = [[0x006A8C64]->0x98]->0xAD8;                                   // g_pSysInterface (global POINTER) -> engine object -> the geometry list object
// if (*(int*)p != 0) sceneList->vf185(1);                                    // vtable +0x2E4, 1 stack arg (the list is re-read from the globals first), result dead
// p += 0x10;
// cur = ([[0x006A8C64]->0x98]->0xAD8)->8;                                    // first element (the globals are re-read)
// while (cur) {
//     flags = cur->0x54 ? *(uint32*)(cur->0x54->0xC + 0x23) : 0x00200002;    // unaligned dword at +0x23
//     if ((flags & 0x00100000) && 0x005BDB40(cur, 0x00100020) & 0xFF) {      // __thiscall RET 4, returns AL
//         o = cur->0x54;                                                      // (cur is the cursor cell, re-read)
//         if (o->vf187() & 0xFF) p = o->vf196(p);                             // vtable +0x2EC (no args) / +0x310 (1 stack arg); the result is the new p
//     }
//     sceneList2->vf21(&cur);                                                 // vtable +0x54, 1 stack arg (the address of the cursor cell, a local); result dead; sceneList2 re-read from the globals
// }
// while (*(int*)p != -1) p = ([[0x006A8C64]->0x18A0]->0x1C)->vf20(p);        // vtable +0x50, 1 stack arg; EAX at the call = the system-interface pointer
// ([[0x006A8C64]->0x18A0]->0x1C)->vf17(p + 4, this->0xAE4 - (p + 4) + this->0xAE8);      // vtable +0x44, 2 stack args; result dead
// return [0x006A8C58]->vf17(mark);                                            // the allocator object read again; EAX = the result of that call
//
// EAX AT THE RET (callee-EAX): EAX is the result of the final vtable +0x44 call on an object of unknown class that may return without writing EAX: the original calls it with EAX = the object's
// vtable pointer (`mov eax,[ecx]`). The first vtable +0x44 call (result kept as `mark`), the vtable +0x310 call (its result becomes p) and the vtable +0x50 call (EAX = the system-interface
// pointer) are likewise called through naked thunks that preload ECX and EAX like the original; the results of the other virtual calls (+0x2E4, +0x2EC returns AL only, +0x54, the middle +0x44)
// are dead or only tested in AL. 0x005BDB40 returns AL (written completely on every path).
// Original frame: `sub esp,8`: the cursor cell is the lower dword (esp0-8), `mark` the upper one (esp0-4); the +0x54 callee writes the cell (4 bytes).
// Global reads: 0x006A8C58 (pointer, 2 reads), 0x006A8C64 (pointer, 5+ reads: before the first list use, per loop iteration, and per tail iteration). Verified in the function lab
// (tests/lab/ZEngineDataBase_CreateBoundTrees.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZEngineDataBase_CreateBoundTrees_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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
const void* asPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(asPtr(h2::rd<uint32_t>(obj, 0)), slot * 4));
}
// ([0x006A8C64]->0x98)->0xAD8: the geometry list object
void* sceneList() {
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    return h2::rdp(eng, 0xAD8);
}
// ([0x006A8C64]->0x18A0)->0x1C: the tree output object
void* treeSink() {
    void* const sys = h2::gp(0x006A8C64);
    void* const a = h2::rdp(sys, 0x18A0);
    return h2::rdp(a, 0x1C);
}
} // namespace

uint32_t __fastcall ZEngineDataBase_CreateBoundTrees(void* self, void* /*edx*/) {
    volatile uint32_t frame[2];                                          // sub esp,8: frame[0] = the cursor cell (esp0-8), frame[1] = mark (esp0-4)
    frame[0] = 0;
    void* const alloc = h2::gp(0x006A8C58);
    const uint32_t m = ZEngineDataBase_CreateBoundTrees_CallEax1(slotFn(alloc, 17), ptrBits(alloc), h2::rd<uint32_t>(alloc, 0), 0x00FF8080u);
    uint32_t p = h2::rd<uint32_t>(self, 0xAE8);
    frame[1] = m;
    if (h2::rd<uint32_t>(asPtr(p), 0) != 0) {
        void* const lst = sceneList();
        h2::vcall<uint32_t>(lst, 185, 1u);
    }
    void* const lst0 = sceneList();
    uint32_t cur = h2::rd<uint32_t>(lst0, 8);
    p += 0x10;
    frame[0] = cur;
    const uint32_t cellp = ptrBits(const_cast<uint32_t*>(&frame[0]));
    while (cur != 0) {
        const uint32_t o54 = h2::rd<uint32_t>(asPtr(cur), 0x54);
        uint32_t flags;
        if (o54 != 0) {
            const uint32_t f = h2::rd<uint32_t>(asPtr(o54), 0xC);
            flags = h2::rd<uint32_t>(asPtr(f), 0x23);
        } else {
            flags = 0x200002u;
        }
        if ((flags & 0x100000u) != 0) {
            const uint32_t r = h2::callThis<uint32_t>(0x005BDB40, asPtr(cur), 0x100020u);
            if ((r & 0xFFu) != 0) {
                const uint32_t obj = h2::rd<uint32_t>(asPtr(frame[0]), 0x54);
                const uint32_t r2 = h2::vcall<uint32_t>(asPtr(obj), 187);
                if ((r2 & 0xFFu) != 0) {
                    p = ZEngineDataBase_CreateBoundTrees_CallEax1(slotFn(asPtr(obj), 196), obj, h2::rd<uint32_t>(asPtr(obj), 0), p);
                }
            }
        }
        void* const lst = sceneList();
        h2::vcall<uint32_t>(lst, 21, cellp);
        cur = frame[0];
    }
    if (h2::rd<uint32_t>(asPtr(p), 0) != 0xFFFFFFFFu) {
        do {
            void* const sys = h2::gp(0x006A8C64);
            void* const a = h2::rdp(sys, 0x18A0);
            void* const sink = h2::rdp(a, 0x1C);
            p = ZEngineDataBase_CreateBoundTrees_CallEax1(slotFn(sink, 20), ptrBits(sink), ptrBits(sys), p);
        } while (h2::rd<uint32_t>(asPtr(p), 0) != 0xFFFFFFFFu);
    }
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t buf = h2::rd<uint32_t>(self, 0xAE8);
    void* const a = h2::rdp(sys, 0x18A0);
    void* const sink = h2::rdp(a, 0x1C);
    const uint32_t q = p + 4u;
    const uint32_t cnt = h2::rd<uint32_t>(self, 0xAE4);
    const uint32_t len = cnt - q + buf;
    h2::vcall<uint32_t>(sink, 17, q, len);
    void* const alloc2 = h2::gp(0x006A8C58);
    return ZEngineDataBase_CreateBoundTrees_CallEax1(slotFn(alloc2, 17), ptrBits(alloc2), h2::rd<uint32_t>(alloc2, 0), frame[1]);
}

} // namespace h2::impl
