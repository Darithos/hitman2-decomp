// ZWINOBJ vtable slot 128 -- 0x004B9D70 -- build a small record (type 1 / kind 2) in the allocator for the current window object, or forward the three arguments to the allocator's vf56 if there is none.
//
//   uint32_t __thiscall ZWINOBJ_vf128(ZWINOBJ* this /*unused*/, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 0xC; EAX = see below
//
// w = 0x004B9C30();                                          // plain RET, ECX is not used (`push ecx` is a stack reservation); returns the current window object or 0
// if (w != 0) {
//     uint32_t loc[3];                                       // `sub esp,0xc`: the original's 12-byte local at entry ESP - 12; the callees write it
//     w.vf18(loc);                                           // vtable +0x48, 1 stack arg
//     edi = w.vf20(loc);                                     // vtable +0x50, 1 stack arg; EAX AT THE CALL = &loc (`lea eax,[esp+8]`): a method that returns without writing EAX leaves EDI = &loc
//     if (loc[0] != 0) {
//         w.vf17(loc);                                       // vtable +0x44, 1 stack arg (result dead)
//         alloc = [[[0x006A8C64] + 0x18A0] + 0x18];          // g_pSysInterface (global POINTER, used unchecked)
//         p = alloc.vf3(edi);                                // vtable +0xC, 1 stack arg; EAX AT THE CALL = the vtable pointer of alloc (`mov eax,[ecx]`); p is written through unchecked
//         p->0x14 = a3;  p->0x08 = 0;  *(uint16_t*)(p+2) = 2;  p->0x18 = 0;  p->0x20 = 0;  *(uint16_t*)(p+4) = (uint16_t)a1;  p->0x24 = a2;  *(uint16_t*)p = 1;
//         return edi;                                        // `mov eax,edi`
//     }
// }
// alloc = [[[0x006A8C64] + 0x18A0] + 0x18];  return alloc.vf56(a1, a2, a3);    // vtable +0xE0, 3 stack args (RET 12); EAX AT THE CALL = a1 (`mov eax,[esp+0x20]` before the first push)
//
// Globals: 0x006A8C64 (read, pointer: once on each path).
// EAX AT THE RET / callee-EAX: path 1 returns EDI = the full EAX of the vf20 call (receiver w = any class, loaded through 0x004B9C30: a method that leaves EAX untouched hands back &loc, the
// ADDRESS OF A STACK LOCAL, which then also goes to alloc.vf3 as its argument); path 2 returns the full EAX of alloc.vf56 (alloc = any class: untouched EAX = a1). vf20 and vf56 go through
// naked thunks that preload ECX/EAX like the original; vf3 (whose result p is dereferenced) does too (EAX = vtable pointer). The address of the local is MY local array (a stack address of this
// frame: junk for every caller, never equal to the original's); the lab normalises it. The local is 16 bytes (the original reserves 12).
// Verified in the function lab (tests/lab/ZWINOBJ_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall WinObj128CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// same with THREE stack arguments (a1 = first C argument)
__declspec(naked) uint32_t __stdcall WinObj128CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
inline uint32_t Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uintptr_t SlotFn(const void* obj, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(h2::rdp(obj, 0), slot * 4)); }
inline void* Allocator() { return h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18); }     // [[[0x006A8C64] + 0x18A0] + 0x18]
} // namespace

uint32_t __fastcall ZWINOBJ_vf128(void* /*this*/, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    alignas(4) uint32_t loc[4] = {0u, 0u, 0u, 0u};                         // the original: 12 bytes at entry ESP - 12
    const uint32_t wv = h2::callCdecl<uint32_t>(0x004B9C30);
    if (wv != 0) {
        void* const w = reinterpret_cast<void*>(static_cast<uintptr_t>(wv));
        h2::vcall<uint32_t>(w, 18, static_cast<void*>(loc));
        const uint32_t edi = WinObj128CallEax1(SlotFn(w, 20), wv, Bits(loc), Bits(loc));
        if (loc[0] != 0) {
            h2::vcall<uint32_t>(w, 17, static_cast<void*>(loc));
            void* const alloc = Allocator();
            const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
            void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(WinObj128CallEax1(SlotFn(alloc, 3), Bits(alloc), vt, edi)));
            h2::wr<uint32_t>(p, 0x14, a3);
            h2::wr<uint32_t>(p, 0x08, 0u);
            h2::wr<uint16_t>(p, 0x02, 2);
            h2::wr<uint32_t>(p, 0x18, 0u);
            h2::wr<uint32_t>(p, 0x20, 0u);
            h2::wr<uint16_t>(p, 0x04, static_cast<uint16_t>(a1));
            h2::wr<uint32_t>(p, 0x24, a2);
            h2::wr<uint16_t>(p, 0x00, 1);
            return edi;
        }
    }
    void* const alloc = Allocator();
    return WinObj128CallEax3(SlotFn(alloc, 56), Bits(alloc), a1, a1, a2, a3);
}

} // namespace h2::impl
