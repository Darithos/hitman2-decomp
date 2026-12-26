// ZEditorGroup vtable slot 110 -- 0x0050FE30 -- property-stream load hook of the editor group: call the (empty) stub 0x0047E340, then skip the current record of the stream with 0x005BF900.
//
//   uint32_t __thiscall ZEditorGroup_vf110(ZEditorGroup* this, void* stream);     // RET 4; EAX = the result of the LAST call (0x005BF900), see below; `entryEax` = the caller's EAX
//
// 0x0047E340(stream)           (ECX = this at the call; the exe has a bare `ret 4` there, so it neither reads ECX nor writes EAX; result ignored)
// return 0x005BF900(stream)    (__thiscall on the stream, no stack args: skips the record; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. In the original NOTHING writes EAX before that call (the only call before it is the `ret 4` stub, then `mov ecx,esi`), so the EAX at its entry is
// the CALLER's EAX at the entry of this function: the function takes `entryEax` (the hook stub copies the caller's EAX into EDX for functions whose 2nd parameter is named so) and the last
// call goes through a small naked thunk that loads ECX and EAX first (same idea as ZDebugGeom_vf110 / ZLNKOBJ_vf110). A plain C++ call could not choose EAX.
// All other paths of 0x005BF900 write EAX completely (movzx eax,al in every iteration, or xor eax,eax before the scan), so only the 0xFF record leaks the entry EAX.
// Verified in the function lab (tests/lab/ZEditorGroup_vf110.cpp), full EAX compared, original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZEditorGroup_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZEditorGroup_vf110(void* self, uint32_t entryEax, void* stream) {
    h2::callThis<void>(0x0047E340, self, stream);
    return ZEditorGroup_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), entryEax);
}

} // namespace h2::impl
