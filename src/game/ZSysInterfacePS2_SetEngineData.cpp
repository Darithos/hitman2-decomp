// ZSysInterface (PS2-named in the project) ::SetEngineData(engine) -- 0x00418080 (vtable slot at 0x0063BF50) -- replace the engine object [this+0x98]: destroy and free the old one if there is one.
//
//   uint32_t __thiscall ZSysInterfacePS2_SetEngineData(ZSysInterface* this, ZEngineDataBase* engine);   // RET 4; EAX: see below
//
// old = this->engine;                         // [this+0x98]
// if (old != 0) {
//     ZEngineDataBase::~ZEngineDataBase(old); // 0x0041C050, thiscall, RET 0 (SEH frame inside), ECX = old
//     operator delete(old);                   // 0x004029D0, __cdecl, ONE argument, caller pops (`add esp,4`)
//     this->engine = engine;
//     return engine;                          // `mov eax,[esp+0x10]` (the argument) then `mov [edi+0x98],eax`
// }
// this->engine = engine;  return <caller's EAX on entry>;      // `mov ecx,[esp+0xC]; mov [edi+0x98],ecx; ret 4`: EAX is NEVER written on this path
//
// EAX at the RET: the new `engine` pointer on the replace path, the caller's EAX on entry otherwise (`entryEax`, the hook stub copies it into EDX for that parameter name). The results of the
// destructor and of operator delete are overwritten by `mov eax,[esp+0x10]`, so they are plain calls.
// Decided from the asm: __thiscall, one stack argument, RET 4 (the vtable 0x0063BF50 is the only reference). The callees are mocked in the lab (0x0041C050 has an SEH frame and many callees).
// Verified in the function lab (tests/lab/ZSysInterfacePS2_SetEngineData.cpp), full EAX and [this+0x98] compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSysInterfacePS2_SetEngineData(void* self, uint32_t entryEax, void* engine) {
    void* const old = rdp(self, 0x98);
    const uint32_t newEngine = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(engine));
    if (old == nullptr) {
        wr<uint32_t>(self, 0x98, newEngine);
        return entryEax;
    }
    h2::callThis<void>(0x0041C050, old);
    h2::callCdecl<void>(0x004029D0, old);
    wr<uint32_t>(self, 0x98, newEngine);
    return newEngine;
}

} // namespace h2::impl
