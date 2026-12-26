// ZActionReloadItem_Save -- 0x004857F0 -- save-game writer of ZActionReloadItem: writes this+0x28, then a flag and, when this+0x24 is set, the value the virtual method returns for it.
//
//   uint32_t __thiscall Save(void* this, void* saveStream);   // RET 4
//   stream << this->field28;                       // 0x0042BDC0, thiscall on the stream, 1 stack arg (the VALUE, pushed through the original's saved-ECX slot), RET 4
//   if (this->field24 != 0) {                      // re-read after the call
//       stream << true;                            // 0x0042BE00, 1 stack arg (1), RET 4
//       v = this->vtable[8](this->field24);        // call [vt+0x20] (vtable stored by the ctor 0x00485760 = 0x0064B430); EAX = this->field24 at the call (preload thunk); re-read after 0x0042BE00
//       return stream << v;                        // 0x0042BDC0; EAX = its result (the callees return the stream in EAX on every path, read)
//   }
//   return stream << false;                        // 0x0042BE00(0); EAX = its result
// The virtual call goes through a naked preload thunk (callee-EAX rule). Verified in tests/lab/ZActionReloadItem_Save.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[esp+8](field24) ; mov edx,[ecx] ; push eax ; call [edx+0x20]    (EAX = field24 at the call)
__declspec(naked) uint32_t __stdcall ZActionReloadItem_Save_Call8(void* /*obj*/, uint32_t /*field24*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x20]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZActionReloadItem_Save(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x28));
    if (h2::rd<uint32_t>(self, 0x24) != 0u) {
        h2::callThis<uint32_t>(0x0042BE00, stream, 1u);
        const uint32_t v = ZActionReloadItem_Save_Call8(self, h2::rd<uint32_t>(self, 0x24));
        return h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    }
    return h2::callThis<uint32_t>(0x0042BE00, stream, 0u);
}

} // namespace h2::impl
