// Routine_ZWINDOW_AdjustScreenMenu -- 0x00551F50 -- ask the object at g_pSysInterface->0x98->0x4 for a value (vtable slot 17) and hand it to the constructor-like helper 0x00552280 (SEH frame, real code never runs in the lab).
//
//   uint32_t __thiscall Routine_ZWINDOW_AdjustScreenMenu(void* this);          // plain RET; EAX = the result of the virtual call (kept in ESI)
//
// eng = [0x006A8C64]->0x98;  obj = eng->0x4;                // g_pSysInterface (global POINTER, used unchecked); obj is an object of an unknown class
// r = obj.vf17(this);                                        // vtable +0x44, __thiscall, 1 stack arg (RET 4): the ENTRY ECX of this function is the argument
// 0x00552280(r /*ECX*/);                                          // __thiscall, no stack args, result ignored (the original returns r, not the callee's EAX)
// return r;
// Callee-EAX: the virtual call's result is returned (mov esi,eax ... mov eax,esi). obj can be any class and a slot-17 method may return without writing EAX (or only AL); then the
// original returns the EAX it had at the call: `mov ecx,eax` makes that EAX = obj (EDX = obj's vtable). The call therefore goes through a naked thunk that preloads ECX, EAX and EDX
// like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX unchanged. The direct call 0x00552280's EAX is overwritten by `mov eax,esi` (not returned).
// Asm compared instruction for instruction with Routine_ZBoxPrimitive_LevelControl21 (0x004FB240): identical but for the callee (0x00552280, a ctor-like function with an SEH frame: mocked in the lab).
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/Routine_ZWINDOW_AdjustScreenMenu.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; mov edx, edxIn ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall AdjustScreenMenu_CallVf17(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 20]       // arg
        mov  ecx, [esp + 12]            // ecxv  (each push moves ESP by 4: the arguments now start at esp+8)
        mov  eax, [esp + 16]            // eaxIn
        mov  edx, [esp + 20]            // edxIn
        call dword ptr [esp + 8]        // fn (the address is read before the return address is pushed)
        ret  20
    }
}
} // namespace

uint32_t __fastcall Routine_ZWINDOW_AdjustScreenMenu(void* self, void* /*edx*/) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::rdp(eng, 0x4);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    const uint32_t objBits = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x44);
    const uint32_t r = AdjustScreenMenu_CallVf17(fn, objBits, objBits, vt, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::callThis<uint32_t>(0x00552280, reinterpret_cast<void*>(static_cast<uintptr_t>(r)));
    return r;
}

} // namespace h2::impl
