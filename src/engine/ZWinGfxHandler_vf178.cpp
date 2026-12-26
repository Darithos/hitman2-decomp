// ZWinGfxHandler vtable slot 178 -- 0x004BC450 -- look up a geometry object by id, build an identity transform in the frame, ask the object for a child (vf106) and tell that child (vf148).
//
//   uint32_t __thiscall ZWinGfxHandler_vf178(ZWinGfxHandler* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0x10
//
// id  = (a3 == 0) ? [this+0x6C] : [this+0x70];
// o   = [0x006A8C64]->0x98 .0x00424330(id);                       // GeomRefToPtr, __thiscall, 1 stack arg (RET 4, tail-jumps to 0x00428470); global POINTER read unchecked; returns 0 or an object
// if (o == 0) return 0;                                           // EAX = ESI = 0
// float frame[12];                                                // sub esp,0x30: [0..2] = 0.0 vector, [3..11] = 9-dword matrix, contiguous (what the callee may write: all 48 bytes)
// frame[0..2] = 0;  0x005C2BE0(&frame[3]);                        // __thiscall (ECX = matrix), plain RET: loads the identity matrix into the 36 bytes
// r = o.vf106(a0, &frame[3], &frame[0], 0, 0, 0, 0);              // vtable +0x1A8, __thiscall, 7 stack args (RET 0x1C inferred: the caller never cleans the stack)
// r.vf148(a1, a2);                                                // vtable +0x250 on the RESULT, 2 stack args, result ignored
// return r;                                                       // mov eax,esi
// Callee-EAX: r = the vf106 result (mov esi,eax). o can be any class, so a slot-106 method may return without writing EAX (or only AL): the original then returns the EAX it had at the call,
// which is `mov eax,[esp+0x4c]` = a0 (ECX = o, EDX = o's vtable). The call therefore goes through a naked thunk that preloads ECX, EAX (a0) and EDX like the original, and the lab mock is a naked
// pass-through that sometimes returns its entry EAX unchanged (then r = a0 is used as an object, so the test points a0 at a valid mock object in those cases).
// 0x00424330 (-> 0x00428470) writes the full EAX on both of its exits (0 or [x+0x54]); 0x005C2BE0 result is not used (overwritten by `mov eax,[esp+0x4c]`); the vf148 result is ignored.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZWinGfxHandler_vf178.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a6..a0 ; mov ecx, ecxv ; mov eax, eaxIn ; mov edx, edxIn ; call fn   -- a __thiscall virtual method with SEVEN stack arguments (RET 0x1C) that may return without writing EAX
__declspec(naked) uint32_t __stdcall GfxHandler_CallVf106(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    __asm {
        push dword ptr [esp + 44]       // a6 (each push moves ESP by 4 and the next argument slides to the same offset)
        push dword ptr [esp + 44]       // a5
        push dword ptr [esp + 44]       // a4
        push dword ptr [esp + 44]       // a3
        push dword ptr [esp + 44]       // a2
        push dword ptr [esp + 44]       // a1
        push dword ptr [esp + 44]       // a0
        mov  ecx, [esp + 36]            // ecxv   (7 pushes: the thunk's arguments now start at esp+32)
        mov  eax, [esp + 40]            // eaxIn
        mov  edx, [esp + 44]            // edxIn
        call dword ptr [esp + 32]       // fn (the address is read before the return address is pushed)
        ret  44
    }
}
} // namespace

uint32_t __fastcall ZWinGfxHandler_vf178(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    const uint32_t id = (a3 == 0u) ? h2::rd<uint32_t>(self, 0x6C) : h2::rd<uint32_t>(self, 0x70);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::callThis<void*>(0x00424330, eng, id);
    if (o == nullptr) return 0u;
    uint32_t frame[12];                                             // 0x30 bytes: the vector (3 dwords) directly below the 9-dword matrix, like the original's frame
    frame[0] = 0u;
    frame[1] = 0u;
    frame[2] = 0u;
    h2::callThis<void>(0x005C2BE0, &frame[3]);
    const uint32_t ob = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o));
    const uint32_t vt = h2::rd<uint32_t>(o, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x1A8);
    const uint32_t r = GfxHandler_CallVf106(fn, ob, a0, vt, a0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&frame[3])), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&frame[0])), 0u, 0u, 0u, 0u);
    h2::vcall<void>(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 0x250 / 4, a1, a2);
    return r;
}

} // namespace h2::impl
