// FUN_004b1040 -- 0x004B1040 -- ZViewNotify (viewnotify.cpp) vtable method (data xref 0x0064E7B4, no direct caller): walk the list at this+0x72, release two values of every node (0x004029D0)
// and delete the list object.
//
//   uint32_t __thiscall FUN_004b1040(void* this);                  // plain RET, no stack argument; entryEax (see below)
//
//   list = this[0x72];  eax = <caller's EAX>;
//   if (list) {
//       list.vf18(&it);                                            // slot 18 (0x48), one stack argument = the 12-byte frame buffer `it`
//       node = eax = this[0x72].vf21(&it);                         // slot 21 (0x54), re-reads this[0x72]; EAX AT THE CALL = the list's vtable pointer (`mov eax,[ecx]`) at the first call, &it in the loop
//       while (node) {
//           if (this[0x9A] == 0) 0x004029D0(node[0x1C]);           // cdecl, one stack argument
//           0x004029D0(node[0x20]);
//           node = eax = this[0x72].vf21(&it);
//       }
//   }
//   list = this[0x72];                                              // re-read
//   if (list) return list.vf0(1);                                   // slot 0 = scalar deleting destructor (one argument); EAX AT THE CALL = the `eax` above (0 after a walk, entry EAX if the first test failed)
//   return eax;
//
// EAX: the result is the vf0 result in full (callee-EAX rule: preload thunk with EAX = `eax`, naked pass-through mock) or, when there is no list, the last vf21 result (0) / the caller's EAX
// (`uint32_t entryEax`). Receiver of slots 0 / 18 / 21: the list object created by 0x005ADE50 (vtable 0x0063B530: slot 0 = 0x00402120 RET 4, 18 = 0x005AE270 RET 4, 21 = 0x005AE2F0 RET 4),
// as stored by ZViewNotify's creator 0x004B0480; every push is the call's own argument.
// pad 0x004B106B(1 byte nop) and 0x004B106C(4 bytes lea esp,[esp]): skipped (alignment filler before the loop, executed once by the original).
// Verified in the function lab (tests/lab/FUN_004b1040.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (an __thiscall method with one stack argument that may return without writing EAX)
__declspec(naked) uint32_t __stdcall FUN_004b1040_T1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t FUN_004b1040_u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t FUN_004b1040_Slot(void* obj, unsigned slot, uint32_t eaxIn, uint32_t a1) {
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u);
    return FUN_004b1040_T1(fn, FUN_004b1040_u32(obj), eaxIn, a1);
}
} // namespace

uint32_t __fastcall FUN_004b1040(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* list = h2::rdp(self, 0x72);
    if (list != nullptr) {
        uint32_t it[3] = {0u, 0u, 0u};                                      // the 12-byte frame buffer
        const uint32_t itp = FUN_004b1040_u32(it);
        h2::vcall<uint32_t>(list, 18, itp);
        list = h2::rdp(self, 0x72);
        void* node = reinterpret_cast<void*>(static_cast<uintptr_t>(FUN_004b1040_Slot(list, 21, h2::rd<uint32_t>(list, 0), itp)));
        eax = FUN_004b1040_u32(node);
        while (node != nullptr) {
            if (h2::rd<uint32_t>(self, 0x9A) == 0u) h2::callCdecl<uint32_t>(0x004029D0, h2::rd<uint32_t>(node, 0x1C));
            h2::callCdecl<uint32_t>(0x004029D0, h2::rd<uint32_t>(node, 0x20));
            list = h2::rdp(self, 0x72);
            node = reinterpret_cast<void*>(static_cast<uintptr_t>(FUN_004b1040_Slot(list, 21, itp, itp)));      // EAX AT THE CALL = `lea eax,[esp+8]` = the address of `it`
            eax = FUN_004b1040_u32(node);
        }
    }
    list = h2::rdp(self, 0x72);
    if (list != nullptr) return FUN_004b1040_Slot(list, 0, eax, 1u);
    return eax;
}

} // namespace h2::impl
