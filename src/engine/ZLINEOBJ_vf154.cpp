// ZLINEOBJ vtable slot 154 -- 0x004C0B60 -- decode one character from the string cursor `pp`, look it up through slot 149 of the object at this+0x120, return a signed byte of the result.
//
//   int32_t __thiscall ZLINEOBJ_vf154(ZLINEOBJ* this, char** pp);   // RET 4; EAX = (int32_t)(int8_t)*(uint8_t*)(result + 0x10), sign-extended (movsx)
//
// (The "string_ops" blocker was only the MOVSX.)
//   obj = *(void**)(this+0x120);  vt = *(void***)obj;                    // the vtable is loaded BEFORE the decode call and kept in EDI
//   cp  = callThis(0x005B2410, pp);                                      // ECX = pp (a UTF-8 style decoder; reads/advances *pp); plain RET, result in EAX, writes EAX fully on every path
//   r   = vt[0x254/4 = 149](obj, cp);                                    // virtual call on obj with the vtable pointer read earlier; RET 4
//   return movsx(*(int8_t*)(r + 0x10));
// The slot 149 receiver is a loaded pointer (any class) and its result is dereferenced, so a partial-EAX callee is not a concern here.
// Verified in the function lab (tests/lab/ZLINEOBJ_vf154.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLINEOBJ_vf154(void* self, void* /*edx*/, void* pp) {
    void* const obj = h2::rdp(self, 0x120);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0)));   // read before the decode call (EDI)
    const uint32_t cp = h2::callThis<uint32_t>(0x005B2410, pp);
    const uint32_t r = reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(vt[149])(obj, cp);
    return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0x10))));
}

} // namespace h2::impl
