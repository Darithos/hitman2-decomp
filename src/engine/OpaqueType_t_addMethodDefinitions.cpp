// OpaqueType_t_addMethodDefinitions -- 0x005DE720 -- register one method list: addMethod(list, "..", "..", "..") and, when list->byte[0xC] is set, registerCallMethod(0x005DF160).
// vtable slot 7 of the OpaqueType_t base vtable 0x0065D648 (data reference at 0x0065D664); callers 0x005E0912 and 0x005E1AAA.
//
//   uint32_t __thiscall OpaqueType_t_addMethodDefinitions(void* this /*kept in EDI, passed on as ECX*/, void* list);   // RET 4
//
//   r = callThis(0x005DF170, list, 0x0069C684, 0x0069C694, 0x006A537C) ;   // 0x005DF170 = OpaqueMethodList_t::addMethod, __thiscall RET 0xC (3 string arguments), ECX = list
//   if (list->byte[0xC] != 0) return callThis(0x005DE6E0, this, 0x005DF160) ;   // RET 4; the original loads ECX = this before the call (the callee's error path hands it to the break hook)
//   return r & 0xFFFFFF00 ;                                                // `mov al,[esi+0xC]` replaced AL (= 0 here) of addMethod's EAX
//
// EAX: 0x005DF170 ends `mov eax,[esp+0x14] ... mov [eax],edx ... ret 0xC` (a full write on its only path), 0x005DE6E0 writes EAX first thing: no entry-EAX preload is needed. The
// returned value is the last call's EAX with AL = the tested byte (0 on the path that skips the second call).
// Verified in the function lab (tests/lab/OpaqueType_t_addMethodDefinitions.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall OpaqueType_t_addMethodDefinitions(void* self, void* /*edx*/, void* list) {
    const uint32_t r = h2::callThis<uint32_t>(0x005DF170, list, 0x0069C684u, 0x0069C694u, 0x006A537Cu);
    if (h2::rd<uint8_t>(list, 0xC) != 0) return h2::callThis<uint32_t>(0x005DE6E0, self, 0x005DF160u);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
