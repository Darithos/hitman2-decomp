// ZSoundSegment_Stop -- 0x004A7FB0 -- vtable method (data ref 0x0064D794): if this+0x6E holds an object, run 0x00454950 on it and copy this+0x72 into [[this+0x6E]+0x18]+0x70.
//
//   uint32_t __thiscall ZSoundSegment_Stop(void* this);   // plain RET, no stack argument; EAX = the caller's EAX (null path) or [this+0x6E] (re-read after the call)
//
//   obj = [this+0x6E];  if (obj == 0) return;                       // EAX untouched: `entryEax` (the hook stub passes the caller's EAX in EDX)
//   0x00454950(obj);                                                // __thiscall, no stack argument, plain RET; its result is overwritten (not returned)
//   [ [ [this+0x6E] + 0x18 ] + 0x70 ] = [this+0x72];                // [this+0x6E] is READ AGAIN after the call (`mov eax,[esi+0x6e]`), then [eax+0x18], then [this+0x72]
//   return [this+0x6E];                                             // EAX = the re-read pointer (the last `mov eax,[esi+0x6e]`)
//
// Callee-EAX: the callee's result never reaches our EAX (overwritten by `mov eax,[esi+0x6e]`), so a plain callThis is correct. Convention read from the asm (ECX = this, RET without argument);
// only a vtable reference exists. Verified in the function lab (tests/lab/ZSoundSegment_Stop.cpp; a callee mock that rewrites this+0x6E / this+0x72 to prove the re-reads). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundSegment_Stop(void* self, uint32_t entryEax) {
    void* const obj = h2::rdp(self, 0x6E);
    if (obj == nullptr) return entryEax;
    h2::callThis<uint32_t>(0x00454950, obj);
    void* const obj2 = h2::rdp(self, 0x6E);
    void* const target = h2::rdp(obj2, 0x18);
    const uint32_t v = h2::rd<uint32_t>(self, 0x72);
    h2::wr<uint32_t>(target, 0x70, v);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj2));
}

} // namespace h2::impl
