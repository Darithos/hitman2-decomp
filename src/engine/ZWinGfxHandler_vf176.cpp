// ZWinGfxHandler vtable slot 176 -- 0x004BC290 -- like vf175 but creates the child with a 4-argument slot-158 call and an extra vf156(arg). Returns the new object (or 0).
//
//   uint32_t __thiscall ZWinGfxHandler_vf176(ZWinGfxHandler* this, ZGROUP* parent, const char* text, uint32_t arg);      // RET 12; EAX = ESI = the result of the slot-158 call (or 0)
//
// ebx = 0x00424330([[0x006A8C64] + 0x98] /*ECX*/, this->0x7C);        // __thiscall, 1 stack arg (RET 4); g_pSysInterface is a global POINTER used unchecked
// if (ebx == 0) return 0;                                             // EAX == EBX == 0 on the early `ret 12`
// esi = parent.vf158(0x0068AC14, 0x0068AC24 /*ADDRESSES of two globals*/, 0, 1);                   // vtable +0x278, 4 stack args; EAX AT THE CALL = ebx
// if (esi != 0) {
//     esi.vf82();                                                     // vtable +0x148
//     0x005BBFA0([esi + 8], 0x00800000, 0);                           // __thiscall, ECX = the dword at esi+8, 2 stack args (RET 8)
//     esi.vf148(ebx);                                                 // vtable +0x250
//     esi.vf139(this->0x80);                                          // vtable +0x22C (read AFTER the previous call)
//     esi.vf156(arg);                                                 // vtable +0x270
//     p = text; if (*p == '%') ++p;  esi.vf149(p);                    // vtable +0x254
//     esi.vf83();                                                     // vtable +0x14C
// }
// return esi;                                                         // `mov eax,esi` on both paths
//
// Globals: 0x006A8C64 (read, pointer, once). Address-of: 0x0068AC14, 0x0068AC24 (only passed along).
// EAX AT THE RET: ESI = the full EAX of the slot-158 call on `parent` (any class; the callee can return without writing EAX): then ESI = the EAX the ORIGINAL had at the call = EBX (the result of
// 0x00424330). The call goes through a naked thunk that preloads ECX/EAX/args like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/ZWinGfxHandler_vf176.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a4..a1 ; call fn   -- __thiscall virtual method with FOUR stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall Gfx176CallEax4(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  edx, [esp + 20]
        mov  ecx, [esp + 24]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
inline uint32_t Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uintptr_t SlotFn(const void* obj, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(h2::rdp(obj, 0), slot * 4)); }
} // namespace

uint32_t __fastcall ZWinGfxHandler_vf176(void* self, void* /*edx*/, void* parent, const char* text, uint32_t arg) {
    const uint32_t id = h2::rd<uint32_t>(self, 0x7C);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ebx = h2::callThis<uint32_t>(0x00424330, engine, id);
    if (ebx == 0) return 0u;
    const uint32_t esi = Gfx176CallEax4(SlotFn(parent, 158), Bits(parent), ebx, Bits(h2::gaddr(0x0068AC14)), Bits(h2::gaddr(0x0068AC24)), 0u, 1u);
    if (esi != 0) {
        void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(esi));
        h2::vcall<uint32_t>(obj, 82);
        h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(obj, 8), 0x00800000u, 0u);
        h2::vcall<uint32_t>(obj, 148, ebx);
        h2::vcall<uint32_t>(obj, 139, h2::rd<uint32_t>(self, 0x80));
        h2::vcall<uint32_t>(obj, 156, arg);
        const char* p = text;
        if (h2::rd<uint8_t>(p, 0) == 0x25) ++p;
        h2::vcall<uint32_t>(obj, 149, Bits(p));
        h2::vcall<uint32_t>(obj, 83);
    }
    return esi;
}

} // namespace h2::impl
