// ZWINDOWS vtable slot 177 -- 0x004BD180 -- walk the chain of objects starting at `obj` (vf9 = next) calling this.vf72 on each until `res->0x10` becomes non-zero or an object does not answer vf115(0x10002E).
//
//   uint32_t __thiscall ZWINDOWS_vf177(ZWINDOWS* this, void* res, void* obj);              // RET 8; EAX see below
//
// if (!obj) return (entryEax & ~0xFF);                       // `xor al,al` and EAX is never written on this path: the CALLER's EAX with AL = 0
// res->0x10 = 0;
// r = 0x00424310([g_pSysInterface]->0x98 /*ECX*/, obj);       // GeomPtrToRef, __thiscall, 1 stack arg; full-EAX writer (0, or 0x004283E0 -> 0x00428370: xor eax,eax / mov eax,ebx on every path)
// res->0x0 = r;
// if (res->0x10 == 0)
//     while (obj) {                                            // `test esi,esi`
//         this.vf72(obj, 0x8000, res);                         // vtable +0x120, 3 stack args (RET 0xC), result ignored
//         obj = obj.vf9();                                     // vtable +0x24, no stack argument; the result is dereferenced at once (a callee that left EAX untouched would crash)
//         e = obj.vf115(0x10002E);                             // vtable +0x1CC, 1 stack arg; only AL is tested (but all of EAX feeds the return value, see below)
//         if (!(e & 0xFF)) obj = 0;
//         if (res->0x10 != 0) break;
//     }
// return (lastEax & ~0xFF) | res->0x10;                        // `mov al,[edi+0x10]`: bits 8..31 are those of the last EAX: r (no loop pass), else the last vf115 result e
// Callee-EAX: vf115 goes through a preload thunk (CallV1: ECX = obj, EAX = obj, EDX = vtable) so that a pass-through callee returns its entry EAX like the original; the lab mock is a naked
// EAX pass-through. vf9's result is a pointer that the original dereferences, so the callee necessarily writes the full EAX; vf72's result is ignored.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZWINDOWS_vf177.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, one stack argument (callee pops it: RET 4)
__declspec(naked) uint32_t __stdcall Vf177w_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 20]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        mov  edx, [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
inline uint32_t Vf177w_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf177w_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZWINDOWS_vf177(void* self, uint32_t entryEax, void* res, void* obj) {
    if (obj == nullptr) return entryEax & 0xFFFFFF00u;
    h2::wr<uint8_t>(res, 0x10, 0u);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, eng, Vf177w_Bits(obj));
    h2::wr<uint32_t>(res, 0, r);
    uint32_t upper = r;
    if (h2::rd<uint8_t>(res, 0x10) == 0) {
        while (obj != nullptr) {
            h2::vcall<uint32_t>(self, 72, Vf177w_Bits(obj), 0x8000u, Vf177w_Bits(res));           // mov edx,[ebx]; call [edx+0x120]
            obj = h2::vcall<void*>(obj, 9);                                                 // mov eax,[esi]; call [eax+0x24]; mov esi,eax
            const uint32_t vtO = h2::rd<uint32_t>(obj, 0);                                  // mov edx,[esi]
            upper = Vf177w_CallV1(Vf177w_Slot(vtO, 115), Vf177w_Bits(obj), Vf177w_Bits(obj), vtO, 0x0010002Eu);
            if ((upper & 0xFFu) == 0) obj = nullptr;                                        // xor esi,esi
            if (h2::rd<uint8_t>(res, 0x10) != 0) break;
        }
    }
    return (upper & 0xFFFFFF00u) | h2::rd<uint8_t>(res, 0x10);
}

} // namespace h2::impl
