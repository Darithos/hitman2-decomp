// ZInputActions::CheckAction(action, arg2) for an action-GROUP base -- 0x00409300 (ZInputActions vtable 0x0063B758, slot 12 at 0x0063B788) -- group check: only when the group is active.
//
//   uint32_t __thiscall ZInputActions_CheckAction_00409300(ZInputActions* this /* ECX is never read */, ActionBase* action, void* unused);   // RET 8
//
// if (!action->IsActive()) return <IsActive's EAX>;                  // 0x00409B10 (thiscall, RET 0), ECX = action; `test al,al`
// return 0x0040A870(action);                                          // CheckGroup: thiscall, RET 0, ECX = action; its EAX is ours
//
// EAX at the RET (callee-EAX rule): the original keeps the EAX of the LAST call: path 1 = the IsActive result in full (AL = 0; bits 8..31 = what EAX held at the call = the caller's EAX on
// entry, possibly mixed with the caller's EBX through `and eax,ebx`), path 2 = the 0x0040A870 result (EAX at that call = the IsActive result; the callee ends `mov al,bl`, so bits 8..31 come
// from its last internal call). Hence `entryEax` (the hook stub copies the caller's EAX into EDX) and both calls through the naked thunk CallThisEax0 (ECX, EAX loaded like the original).
// Neither `this` nor the second stack argument is read.
// Limit: IsActive's `and eax,ebx` ORs the CALLER'S EBX into bits 8..31 on its recursive path; a C++ body cannot hand the caller's EBX on (the lab mocks the callee).
// Decided from the asm: RET 8, the first stack argument is the action (`mov esi,[esp+8]` after `push esi`), ECX unread; the vtable is the only reference (0x0063B788).
// Verified in the function lab (tests/lab/ZInputActions_CheckAction_00409300.cpp), full EAX compared, original entered through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- an original __thiscall method WITHOUT stack arguments (RET 0) that may return without writing all of EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_CheckAction_00409300_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]             // fn
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        call edx
        ret  12
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZInputActions_CheckAction_00409300(void* /*self*/, uint32_t entryEax, void* action, void* /*unused*/) {
    const uint32_t r = ZInputActions_CheckAction_00409300_CallThisEax0(h2::resolveCall(0x00409B10), u32(action), entryEax);
    if ((r & 0xFFu) == 0) return r;
    return ZInputActions_CheckAction_00409300_CallThisEax0(h2::resolveCall(0x0040A870), u32(action), r);
}

} // namespace h2::impl
