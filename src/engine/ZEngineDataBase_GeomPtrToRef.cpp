// ZEngineDataBase::GeomPtrToRef -- 0x00424300 -- forward to the sub-object at +0x4: tail-jump to 0x00428370 with ECX = this->0x4 and the same argument.
//
//   uint32_t __thiscall ZEngineDataBase_GeomPtrToRef(ZEngineDataBase* this, void* geom);       // RET 4 (the callee's); EAX = the 0x00428370 result
//
// mov ecx,[ecx+4] ; jmp 0x00428370.  The callee is __thiscall with one stack argument (`ret 4`) and writes the whole EAX on every exit (xor eax,eax / mov eax,ebx).
// Verified in the function lab (tests/lab/ZEngineDataBase_GeomPtrToRef.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_GeomPtrToRef(void* self, void* /*edx*/, void* geom) {
    return h2::callThis<uint32_t>(0x00428370, rdp(self, 0x4), geom);
}

} // namespace h2::impl
