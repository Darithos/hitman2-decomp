// ZInputActions::RemoveActionMap(map) -- 0x00408230 (ZInputActions vtable 0x0063B758, slot 4 at 0x0063B768) -- drop one reference of an action map; at zero remove it from the map
// list [this+0x121C], destroy it and free it.
//
//   uint32_t __thiscall ZInputActions_RemoveActionMap_00408230(ZInputActions* this, ZActionMap* map);   // RET 4; EAX: see below
//
// if (--*(int*)(map + 0x21) != 0) return <caller's EAX on entry>;     // `dec dword [esi+0x21]; jnz` (the counter sits at an odd offset); EAX is never written on this path
// list = this->mapList;                                              // [this+0x121C], a ZWINOBJSPRITEHOLDER/REFTAB-like list object (vtable 0x0063B530)
// list->vf15(map);                                                   // slot 0x3C = 0x005AE200 -> 0x005AE210 (Remove(item), RET 4); EAX at the call = the list's vtable pointer (`mov eax,[ecx]`)
// ZActionMap::~ZActionMap(map);                                      // 0x00409C70 thiscall, RET 0, ECX = map; writes EAX on every path; EAX at the call = the vf15 result
// operator delete(map);                                              // 0x004029D0 __cdecl, ONE argument (caller pops: `add esp,4`); EAX at the call = the destructor's result
//
// EAX at the RET: path 1 = the caller's EAX unchanged (`entryEax`, the hook stub copies it into EDX); path 2 = the result of operator delete, which is `call [allocator.vt+0xC]; ret`
// or a `jmp 0x005A0D12`: it can return without writing EAX (the allocator's EAX at that call is its vtable pointer), so the delete call goes through the naked thunk CallCdeclEax1
// with EAX = the destructor result. The vf15 call also goes through a thunk (EAX = the list's vtable pointer; its result is only the destructor's entry EAX, which that callee overwrites).
// Decided from the asm: __thiscall, one stack argument, RET 4; 0x004029D0 is cdecl with one pushed argument (`push esi; call; add esp,4`).
// Verified in the function lab (tests/lab/ZInputActions_RemoveActionMap_00408230.cpp), full EAX and the counter compared; vf15 and delete are naked pass-through mocks. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_RemoveActionMap_00408230_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
// mov eax,eaxIn ; push a1 ; call fn ; add esp,4   -- an original __cdecl function with ONE stack argument (caller cleans up) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_RemoveActionMap_00408230_CallCdeclEax1(uintptr_t fn, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 12]       // a1
        mov  edx, [esp + 8]             // fn
        mov  eax, [esp + 12]            // eaxIn
        call edx
        add  esp, 4
        ret  12
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZInputActions_RemoveActionMap_00408230(void* self, uint32_t entryEax, void* map) {
    const uint32_t refs = rd<uint32_t>(map, 0x21) - 1u;
    wr<uint32_t>(map, 0x21, refs);
    if (refs != 0) return entryEax;
    void* const list = rdp(self, 0x121C);
    const uint32_t vt = rd<uint32_t>(list, 0);
    ZInputActions_RemoveActionMap_00408230_CallThisEax1(rd<uint32_t>(rdp(list, 0), 15u * 4u), u32(list), vt, u32(map));                          // call [vt+0x3C]; result unused
    const uint32_t eax = h2::callThis<uint32_t>(0x00409C70, map);                                                                                                // the destructor writes EAX on every path
    return ZInputActions_RemoveActionMap_00408230_CallCdeclEax1(h2::resolveCall(0x004029D0), eax, u32(map));                                    // push esi; call 0x004029D0; add esp,4
}

} // namespace h2::impl
