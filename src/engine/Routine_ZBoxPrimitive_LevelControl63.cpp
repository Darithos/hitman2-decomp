// Routine_ZBoxPrimitive_LevelControl63 -- 0x00501CF0 -- ask the object at g_pSysInterface->0x98->0x4 (virtual slot 17) for a result, hand that result to 0x00501D20, return it.
//
//   uint32_t __thiscall Routine_ZBoxPrimitive_LevelControl63(void* this);          // plain RET, no stack arguments; EAX = the result of the virtual call (see below)
//
// helper = [0x006A8C64]->0x98;                        // g_pSysInterface (global POINTER, used unchecked), its engine object
// obj    = helper->0x4;
// r      = obj->vf17(this);                           // vtable +0x44, __thiscall, 1 stack argument = the caller's ECX (`push ecx`), RET 4
// 0x00501D20(ECX = r);                                // __thiscall, no stack arguments, result ignored
// return r;
//
// EAX AT THE RET: the result of the virtual call, kept in ESI. obj is a pointer loaded from memory, so its class is unknown and the slot target may return without writing EAX (then the
// original returns the EAX it had at the call: `mov ecx,eax` left it at obj). The call therefore goes through a small naked thunk that preloads ECX and EAX (= obj) like the original;
// the lab mock sometimes returns its entry EAX unchanged / only writes AL to prove it. The direct callee 0x00501D20's EAX is not used (ESI is returned), so it is a plain call.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/Routine_ZBoxPrimitive_LevelControl63.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall Routine_ZBoxPrimitive_LevelControl63_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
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
} // namespace

uint32_t __fastcall Routine_ZBoxPrimitive_LevelControl63(void* self, void* /*edx*/) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const obj = h2::rdp(helper, 0x4);
    const uint32_t slotFn = h2::rd<uint32_t>(h2::rdp(obj, 0), 17 * 4);
    const uint32_t r = Routine_ZBoxPrimitive_LevelControl63_CallEax1(slotFn, ptrBits(obj), ptrBits(obj), ptrBits(self));
    h2::callThis<void>(0x00501D20, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
    return r;
}

} // namespace h2::impl
