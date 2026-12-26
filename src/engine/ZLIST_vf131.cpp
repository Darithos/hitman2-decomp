// ZLIST::vf131 -- 0x00445300 -- if there is a helper object at this->0x18: call vf134(value, 0) on this and vf15(value) on the helper.
//
//   uint32_t __thiscall ZLIST_vf131(ZLIST* this, uint32_t value);                                     // RET 4; RETURNS 0 (no helper) or the result of the helper's vf15 (callers use it)
//
// if (this->0x18) { this.vf134(value, 0);  return this->0x18.vf15(value); }  // this->0x18 is re-read after the first call
// return 0;                                                                  // EAX = the (zero) this->0x18 that was just tested
//
// EAX AT THE CALLS (review fix, eax audit; HOOKED in the played set): the helper's vf15 result is returned, and the vf134 result is NOT ignored by the original: nothing writes EAX
// between the two calls (`mov ecx,[esi+0x18] ; mov edx,[ecx] ; push edi`), so vf15 is entered with EAX = the vf134 result. Real methods of both slots can return without writing EAX
// (slot 134: ZLIST's own 0x00445430 on an early path, 0x00486160 `xor al,al` (AL only), 0x004070F0), which hands the caller's EAX back, so the ORIGINAL's result depends on the EAX at
// each call. A plain C++ call returns whatever EAX the compiler held, so both calls go through naked thunks (CallEax2 / CallEax1) that load ECX and EAX like the original and push the
// arguments:
//   this.vf134(value, 0):   ECX = this, EAX = this's vtable pointer (`mov eax,[esi]`)       -> r1
//   helper.vf15(value):     ECX = the helper (this->0x18 re-read after the first call), EAX = r1  -> the returned EAX
//
// Verified in the function lab (tests/lab/ZLIST_vf131.cpp), full EAX compared; both slot mocks are naked EAX pass-through stubs.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
// a1 is the first C argument (pushed last, at the lower address); this thunk pops its own 5 dwords.
__declspec(naked) uint32_t __stdcall ZLIST_vf131_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
// same with ONE stack argument (RET 4); this thunk pops its own 4 dwords.
__declspec(naked) uint32_t __stdcall ZLIST_vf131_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t vtOf(uint32_t obj) { return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 0); }
// The method pointer in slot `slot` of the vtable at address `vt`.
inline uintptr_t slotOf(uint32_t vt, unsigned slot) { return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZLIST_vf131(void* self, void* /*edx*/, uint32_t value) {
    if (rd<uint32_t>(self, 0x18) == 0) return 0;
    const uint32_t vt = rd<uint32_t>(self, 0);                                           // MOV EAX,[ESI]: also the EAX at the call
    const uint32_t r1 = ZLIST_vf131_CallEax2(slotOf(vt, 134), u32(self), vt, value, 0u);
    const uint32_t helper = rd<uint32_t>(self, 0x18);                                    // re-read after the call
    return ZLIST_vf131_CallEax1(slotOf(vtOf(helper), 15), helper, r1, value);            // EAX = the vf134 result
}

} // namespace h2::impl
