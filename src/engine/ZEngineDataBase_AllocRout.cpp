// ZEngineDataBase::AllocRout -- 0x00422810 -- create (or share) a routine object of a class and register the class info with it.
//
//   uint32_t __thiscall ZEngineDataBase_AllocRout(ZEngineDataBase* this, const char* name, void* geom /*unused*/, ZROUTCLASSINFO* ci);   // RET 0xC; EAX = the routine object
//
// if (!ci) { ci = GetClassInfo(name, 1) [0x00422C00, __stdcall, 2 args: it reads a global list, not ECX];  if (!ci) return 0; }
// if (ci->0x2B & 0x800) {                                  // shared singleton routine
//     o = ci->0x3F;  if (!o) { o = (*(fn*)(ci + 0x47))(ECX = ci->0x18);  ci->0x3F = o; }       // __thiscall function pointer stored in the class info, no stack args
//     ci->0x43 = ci->0x43 + 1;                             // use count, re-read after the create call
//     o.vf25(ci, -1);                                      // vtable slot 0x64 / 4 = 25
//     return o;
// }
// o = (*(fn*)(ci + 0x47))(ECX = ci->0x18);  o.vf25(ci, -1);  return o;
// EAX at every ret: the routine object (EDI kept across the vf25 call), or 0 when no class info was found. The vf25 result is NOT returned.
// `this` and `geom` (the third argument) are not used. Verified in the function lab (tests/lab/ZEngineDataBase_AllocRout.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_AllocRout(void* /*self*/, void* /*edx*/, const char* name, void* /*geom*/, void* classInfo) {
    typedef void*(__thiscall * CreateFn)(void*);
    void* ci = classInfo;
    if (ci == nullptr) {
        ci = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callStd<uint32_t>(0x00422C00, name, 1u)));
        if (ci == nullptr) return 0u;
    }
    void* obj;
    if ((rd<uint32_t>(ci, 0x2B) & 0x800u) != 0) {
        obj = rdp(ci, 0x3F);
        if (obj == nullptr) {
            obj = reinterpret_cast<CreateFn>(static_cast<uintptr_t>(rd<uint32_t>(ci, 0x47)))(rdp(ci, 0x18));
            wr<uint32_t>(ci, 0x3F, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
        }
        wr<uint32_t>(ci, 0x43, rd<uint32_t>(ci, 0x43) + 1u);
    } else {
        obj = reinterpret_cast<CreateFn>(static_cast<uintptr_t>(rd<uint32_t>(ci, 0x47)))(rdp(ci, 0x18));
    }
    h2::vcall<void>(obj, 25, static_cast<const void*>(ci), 0xFFFFFFFFu);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
}

} // namespace h2::impl
