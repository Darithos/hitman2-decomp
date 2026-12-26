// ZActionMap::GetActionValue(action) -- 0x0040A460 (ZActionMap vtable slot 8 at 0x0063B824) -- the value (a signed byte) of one action base object.
//
//   uint32_t __thiscall ZActionMap_GetActionValue_0040A460(ZActionMap* this /* ECX is never read */, ActionBase* action);   // RET 4
//
// if (action == 0) return 0;                                   // `xor al,al`
// if (!action->IsActive()) return 0;                           // 0x00409B10 (ZInputActionBase_IsActive, thiscall, RET 0), `test al,al`
// switch (action->type /* [+0] */) {
//   case 0:  return *(uint8_t*)(action->target /* [+4] */ + 0x41);          // `mov eax,[edx+4]; mov al,[eax+0x41]`
//   case 1:  return 0x0040A900(action->target);                              // thiscall, RET 0, ECX = [action+4] (an action GROUP: max of its members' values)
//   default: return 0;
// }
//
// EAX at every RET (callee-EAX rule; only AL is written on most paths, so bits 8..31 are what EAX held):
//   action == 0               : entry EAX, AL = 0                                   -> `entryEax` (the hook stub copies the caller's EAX into EDX)
//   IsActive == 0             : EAX the IsActive call returned, AL = 0               (EAX at that call = entry EAX)
//   type 0                    : the pointer [action+4] with its low byte replaced by the byte read
//   type 1                    : the result of 0x0040A900 (EAX at that call = 1: `mov eax,[edx]; cmp eax,1`): callee returns after `mov al,bl`, so bits 8..31 come from
//                               its last internal call; the call goes through the naked thunk CallThisEax0 which loads ECX and EAX = 1 like the original
//   other type                : the type value [action] with AL = 0
// Calls 0x00409B10 (partial EAX: `xor al,al` / `mov al,bl` / `and eax,ebx`) and 0x0040A900 (partial EAX) are mocked in the lab. The original keeps `action` in EDX across the
// 0x00409B10 call (that callee never writes EDX); here it is simply re-read from the argument.
// Limit: 0x00409B10's `and eax,ebx` mixes the CALLER'S EBX into bits 8..31 on its recursive path; a C++ body cannot hand the caller's EBX on (the lab mocks the callee).
// Verified in the function lab (tests/lab/ZActionMap_GetActionValue_0040A460.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- an original __thiscall method WITHOUT stack arguments (RET 0) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZActionMap_GetActionValue_0040A460_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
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

uint32_t __fastcall ZActionMap_GetActionValue_0040A460(void* /*self*/, uint32_t entryEax, void* action) {
    if (action == nullptr) return entryEax & 0xFFFFFF00u;
    const uint32_t r = ZActionMap_GetActionValue_0040A460_CallThisEax0(h2::resolveCall(0x00409B10), u32(action), entryEax);
    if ((r & 0xFFu) == 0) return r & 0xFFFFFF00u;
    const uint32_t type = rd<uint32_t>(action, 0);
    if (type == 0) {
        const uint32_t target = rd<uint32_t>(action, 4);
        return (target & 0xFFFFFF00u) | rd<uint8_t>(rdp(action, 4), 0x41);
    }
    if (type == 1) return ZActionMap_GetActionValue_0040A460_CallThisEax0(h2::resolveCall(0x0040A900), rd<uint32_t>(action, 4), type);
    return type & 0xFFFFFF00u;
}

} // namespace h2::impl
