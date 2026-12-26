// FUN_00428e00 -- 0x00428E00 -- geombuffer.cpp: find a record by key a1 in the table [this+0x40] (12-byte records, count [this+0x48]), find the entry with key a2 in its sub-table (8-byte entries at
// [this+0x44] + 8*[rec+4], count [rec+8]); when found with a positive refcount: decrement it, create an object with vf3 and initialise it through vf0.
//
//   uint32_t __thiscall FUN_00428e00(void* this, uint32_t a0, uint32_t a1, uint32_t a2);   // RET 0xC (convention from the asm: ECX read first, three stack arguments)
//
//   n = [this+0x48] ; if (n == 0) return 0 ;                                         // EAX = 0 in full on every failure exit
//   bl = 0 ; loop: if ([[this+0x40] + bl*12] == a1) break ; ++bl (8-bit) ; if (bl == n) return 0 ;
//   rec = [this+0x40] + bl*12 ; ent = [this+0x44] + [rec+4]*8 ; cnt = [rec+8] ; if (cnt == 0) return 0 ;
//   for (e = 0; e != cnt; ++e, ent += 8) if ([ent] == a2) break ;  if (e == cnt) return 0 ;
//   if ([ent+4] == 0) return 0 ;  [ent+4] -= 1 ;
//   o = this.vf3() ;                                                                 // call [vt+0xC], no argument (RET), result = the new object
//   this.vf0(a0, a2, o) ;                                                            // call [vt+0], three stack arguments pushed o, a2, a0 (RET 0xC at the slot target: pops 3, the audit's
//                                                                                    // pop set for slot 0 at this site is [3]); result unused
//   [o+0x59] = (bl + 1) (byte) ;  return o ;
//
// EAX at the RET = ESI = the vf3 result in full. Callee-EAX rule: the vf3 call enters with EAX = the vtable pointer (`mov eax,[edi]`) and may return without writing EAX: it goes through a
// naked preload thunk. Slot numbers are displacement/4 on the vtable pointer stored in [this] (stored vtable address of the class not identified). The two `cmp edx,ecx / jz` after the
// entry search and the null test of the record pointer are dead tests (executed, never taken).
// Verified in the function lab (tests/lab/FUN_00428e00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,[ecx] ; call [eax+0xC]   (EAX = vtable pointer at the call; the slot pops nothing)
__declspec(naked) uint32_t __stdcall E00_Call3(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0xC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00428e00(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x48);
    if (n == 0u) return 0u;
    uint8_t* const base = static_cast<uint8_t*>(h2::rdp(self, 0x40));
    uint8_t bl = 0u;
    uint32_t idx = 0u;
    for (;;) {
        if (h2::rd<uint32_t>(base, idx * 12u) == a1) break;
        ++bl;
        idx = bl;
        if (idx == n) return 0u;
    }
    uint8_t* const rec = base + static_cast<uint32_t>(bl) * 12u;
    uint32_t ent = h2::rd<uint32_t>(self, 0x44) + h2::rd<uint32_t>(rec, 4) * 8u;
    const uint32_t cnt = h2::rd<uint32_t>(rec, 8);
    if (cnt == 0u) return 0u;
    uint32_t e = 0u;
    while (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(ent)), 0) != a2) {
        ent += 8u;
        ++e;
        if (e == cnt) return 0u;
    }
    void* const entp = reinterpret_cast<void*>(static_cast<uintptr_t>(ent));
    uint32_t refs = h2::rd<uint32_t>(entp, 4);
    if (refs == 0u) return 0u;
    --refs;
    h2::wr<uint32_t>(entp, 4, refs);
    const uint32_t o = E00_Call3(self);
    h2::vcall<uint32_t>(self, 0, a0, a2, o);
    ++bl;
    h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(o)), 0x59, bl);
    return o;
}

} // namespace h2::impl
