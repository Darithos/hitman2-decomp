// CActionController_Remove -- 0x00488DE0 -- CActionController::Remove(CAction*) (action.cpp): convert the action pointer to its handle form (the inlined ConvPtr) and remove it from the section list
// at this+0x76 when it is in it.
//
//   uint32_t __thiscall CActionController_Remove(void* this, uint32_t action);   // RET 4; EAX = -1 (not found) or the result of 0x004884F0 (full dwords)
//
//   h = ConvPtr(action):   if (action == 0) h = 0;                    // `xor eax,eax`
//       else if (g->vf7(action) != 0) h = 0;                          // g = [0x006A8C58] (vtable 0x0063C158): slot 7 (0x1C), RET 4 (0x0041A6C0), EAX at the call = the vtable pointer; the result is only tested
//       else { g = [0x006A8C58] (RE-READ);
//              if (g->8 != 0 && g->0xC <= action && action < g->0x10) h = g->8(action);        // `mov ecx,esi ; call eax`: pointer stored in the object, ECX = action, EAX = the pointer, no stack arg
//              else { if ([action-4] == 0) g->vf41(action); h = [action-4]; } }                // slot 41 (0xA4), RET 4 (0x0041AC70), result ignored
//   p = this + 0x76;
//   i = 0x00488590(p, h);                                              // Find: __thiscall, 1 stack arg (RET 4), index or -1, writes all of EAX
//   if (i != -1) i = 0x004884F0(p, i);                                 // Remove(index): __thiscall, 1 stack arg (RET 4); starts with `mov eax,[esp+4]`, so EAX is written on every path
//   return i;
//
// Callee-EAX: slot 7 and the `call eax` target are called through naked thunks entering with EAX = the vtable pointer / the function pointer, as the original; 0x00488590 and 0x004884F0 write all of EAX
// (asm read), plain callThis. Mixed-pop check (rule (m)): same receiver and slots as CActionController_Add: slot 7 -> `ret 4`, slot 41 -> `ret 4` in vtable 0x0063C158; one push per call, each consumed by
// its own call; the epilogue (`pop edi ; pop esi ; ret 4`) is sensitive. Not a naked case.
// The `call eax` callee's convention is assumed (no stack argument, ECX = the object), as in ZAllocMany_vf190. Callers: none direct (vtable slot only).
// Global: 0x006A8C58 (pointer, unchecked, read twice on the full path, none when action == 0). x87: none.
// Verified in the function lab (tests/lab/CActionController_Remove.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* CAR_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// mov ecx,obj ; mov eax,[ecx] ; push arg ; call [eax+0x1C]
__declspec(naked) uint32_t __stdcall CAR_CallSlot7(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x1C]
        ret  8
    }
}
// mov eax,fn ; mov ecx,arg ; call eax
__declspec(naked) uint32_t __stdcall CAR_CallFn(uint32_t /*fn*/, uint32_t /*ecx*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        call eax
        ret  8
    }
}
} // namespace

uint32_t __fastcall CActionController_Remove(void* self, void* /*edx*/, uint32_t action) {
    uint32_t h;
    if (action == 0u) {
        h = 0u;
    } else {
        void* const g = h2::gp(0x006A8C58);
        if (CAR_CallSlot7(g, action) != 0u) {
            h = 0u;
        } else {
            void* const g2 = h2::gp(0x006A8C58);
            const uint32_t fn = h2::rd<uint32_t>(g2, 0x8);
            if (fn != 0u && h2::rd<uint32_t>(g2, 0xC) <= action && action < h2::rd<uint32_t>(g2, 0x10)) {
                h = CAR_CallFn(fn, action);
            } else {
                if (h2::rd<uint32_t>(CAR_P(action), static_cast<uintptr_t>(-4)) == 0u) h2::vcall<uint32_t>(g2, 41, action);
                h = h2::rd<uint32_t>(CAR_P(action), static_cast<uintptr_t>(-4));
            }
        }
    }
    void* const p = static_cast<uint8_t*>(self) + 0x76;
    const uint32_t i = h2::callThis<uint32_t>(0x00488590, p, h);
    if (i != 0xFFFFFFFFu) return h2::callThis<uint32_t>(0x004884F0, p, i);
    return i;
}

} // namespace h2::impl
