// CActionController_Add -- 0x00488D70 -- CActionController::Add(CAction*) (action.cpp): convert the action pointer to its handle form (the inlined ConvPtr), and add it to the section list at this+0x76
// unless it is already in it.
//
//   uint32_t __thiscall CActionController_Add(void* this, uint32_t action);     // RET 4; EAX = the result of 0x00488590 (when != -1), else of 0x004884C0: full dwords
//
//   h = action;
//   if (h != 0) {                                                     // ConvPtr(h), inlined, g = [0x006A8C58] (the handle manager / allocator object, vtable 0x0063C158 stored by 0x0041B2xx)
//       if (g->vf7(h) != 0) h = 0;                                    // slot 7 (0x1C), RET 4 (read from the vtable: 0x0041A6C0 `ret 4`); EAX at the call = the vtable pointer ([ecx]); only the zero test of the result
//       else {
//           g = [0x006A8C58];                                         // RE-READ (the original reloads ecx)
//           if (g->8 != 0 && g->0xC <= h && h < g->0x10) h = g->8(h);       // `mov ecx,esi ; call eax`: a function pointer stored in the object, ECX = h, EAX = the pointer, no stack arg; its result is h
//           else { if ([h-4] == 0) g->vf41(h); h = [h-4]; }                   // slot 41 (0xA4), RET 4 (0x0041AC70 `ret 4`), result ignored; h = the dword before the object
//       }
//   }
//   p = this + 0x76;
//   i = 0x00488590(p, h);                                             // Find: __thiscall, 1 stack arg (RET 4); returns the index or -1; writes all of EAX (xor eax,eax / or eax,-1 / counter)
//   if (i == -1) i = 0x004884C0(p, h);                                // Add: __thiscall, 1 stack arg (RET 4); `mov eax,[ecx+0x620] ; inc eax ; ...` writes all of EAX
//   return i;
//
// Callee-EAX: slot 7 is called through a naked thunk with EAX = the vtable pointer; the `call eax` target through a naked thunk with EAX = the pointer (its result is stored in h and then pushed);
// 0x00488590 and 0x004884C0 write all of EAX on every path (asm read), so plain callThis.
// Mixed-pop check (rule (m)): receiver g = the object of vtable 0x0063C158 (stored at 0x0041B281 by the function that sets [0x006A8C58]); its slot 7 -> 0x0041A6C0 `ret 4`, slot 41 -> 0x0041AC70 `ret 4`:
// both calls push one argument and the callee pops it; the function ends in `pop edi ; pop esi ; ret 4` (sensitive). Not a naked case. Subclass vtables of that class were not enumerated.
// The `call eax` callee's convention is assumed (no stack argument, ECX = the object): as the sibling ZAllocMany_vf190 does for the same pointer [g+8]. Callers: none direct (vtable slot only).
// Global: 0x006A8C58 (pointer, unchecked, read twice on the full path, none when action == 0). x87: none.
// Verified in the function lab (tests/lab/CActionController_Add.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* CAA_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// mov ecx,obj ; mov eax,[ecx] ; push arg ; call [eax+0x1C]
__declspec(naked) uint32_t __stdcall CAA_CallSlot7(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x1C]
        ret  8
    }
}
// mov eax,fn ; mov ecx,arg ; call eax
__declspec(naked) uint32_t __stdcall CAA_CallFn(uint32_t /*fn*/, uint32_t /*ecx*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        call eax
        ret  8
    }
}
} // namespace

uint32_t __fastcall CActionController_Add(void* self, void* /*edx*/, uint32_t action) {
    uint32_t h = action;
    if (h != 0u) {
        void* const g = h2::gp(0x006A8C58);
        if (CAA_CallSlot7(g, h) != 0u) {
            h = 0u;
        } else {
            void* const g2 = h2::gp(0x006A8C58);
            const uint32_t fn = h2::rd<uint32_t>(g2, 0x8);
            if (fn != 0u && h2::rd<uint32_t>(g2, 0xC) <= h && h < h2::rd<uint32_t>(g2, 0x10)) {
                h = CAA_CallFn(fn, h);
            } else {
                if (h2::rd<uint32_t>(CAA_P(h), static_cast<uintptr_t>(-4)) == 0u) h2::vcall<uint32_t>(g2, 41, h);
                h = h2::rd<uint32_t>(CAA_P(h), static_cast<uintptr_t>(-4));
            }
        }
    }
    void* const p = static_cast<uint8_t*>(self) + 0x76;
    const uint32_t i = h2::callThis<uint32_t>(0x00488590, p, h);
    if (i == 0xFFFFFFFFu) return h2::callThis<uint32_t>(0x004884C0, p, h);
    return i;
}

} // namespace h2::impl
