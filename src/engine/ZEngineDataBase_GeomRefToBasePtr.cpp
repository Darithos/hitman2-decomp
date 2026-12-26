// ZEngineDataBase::GeomRefToBasePtr -- 0x00424320 -- forward to the sub-object at +0x4: tail-jump to 0x00428400 with ECX = this->0x4 and the same argument.
//
//   uint32_t __thiscall ZEngineDataBase_GeomRefToBasePtr(ZEngineDataBase* this, uint32_t ref);   // RET 4 (the callee's); EAX = the 0x00428400 result
//
// mov ecx,[ecx+4] ; jmp 0x00428400.  The callee is __thiscall with one stack argument (`ret 4`) and writes the whole EAX on every exit (xor eax,eax / mov eax,[...]).
// Verified in the function lab (tests/lab/ZEngineDataBase_GeomRefToBasePtr.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_GeomRefToBasePtr(void* self, void* /*edx*/, uint32_t ref) {
    return h2::callThis<uint32_t>(0x00428400, rdp(self, 0x4), ref);
}

} // namespace h2::impl
