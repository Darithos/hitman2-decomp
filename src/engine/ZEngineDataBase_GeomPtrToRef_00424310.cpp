// ZEngineDataBase::GeomPtrToRef (second overload) -- 0x00424310 -- forward to the sub-object at +0x4: tail-jump to 0x004283E0 with ECX = this->0x4 and the same argument.
//
//   uint32_t __thiscall ZEngineDataBase_GeomPtrToRef_00424310(ZEngineDataBase* this, void* geomHolder);   // RET 4 (the callee's); EAX = the 0x004283E0 result
//
// mov ecx,[ecx+4] ; jmp 0x004283E0.  The callee takes one stack argument (`ret 4` on both exits); it does not read ECX itself but passes it on (tail jump into 0x00428370), so ECX
// must be this->0x4. Every exit of the callee writes the whole EAX (`mov eax,[esp+4]` first), the result is returned as is.
// Verified in the function lab (tests/lab/ZEngineDataBase_GeomPtrToRef_00424310.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_GeomPtrToRef_00424310(void* self, void* /*edx*/, void* arg) {
    return h2::callThis<uint32_t>(0x004283E0, rdp(self, 0x4), arg);
}

} // namespace h2::impl
