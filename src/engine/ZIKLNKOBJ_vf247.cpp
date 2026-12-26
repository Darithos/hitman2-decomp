// ZIKLNKOBJ vtable slot 247 -- 0x00470830 -- if the link list (this+0x1F1) is non-empty: take the first entry's object, OR its flag word (vf1) into this+0x105 and register it with the sub-object at this+0x1F5.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf247(ZIKLNKOBJ* this);      // RET 0; EAX: see below
//
//   list = *(void**)(this + 0x1F1);  if (list == 0) return <caller's EAX>;                // entryEax
//   if (list->vf5() /*count, vtable +0x14*/ == 0) return 0;
//   list = *(void**)(this + 0x1F1);                                                         // re-read
//   it[3];  list->vf18(it);                                                                 // +0x48: begin(iterator out)   ... the 12-byte stack buffer `sub esp,0xC`
//   list = *(void**)(this + 0x1F1);                                                         // re-read again
//   e = *(void**)list->vf21(it);                                                            // +0x54: next(iterator) -> pointer to a slot holding the object pointer; the object = the dword in it
//   *(uint32_t*)(this + 0x105) |= e->vf1();                                                 // +4, no args; `or [esi+0x105],eax` reads the field AFTER the call
//   return 0x00472270(*(void**)(this + 0x1F5), e);                                          // __thiscall, 1 stack arg (RET 4); EAX = its result
//
// EAX AT THE RET (R1): no list -> the CALLER's EAX unchanged (the function writes EAX nowhere on that path): `uint32_t entryEax` second parameter (the hook stub passes the caller's EAX in EDX);
// count == 0 -> 0 (the call's own zero result); otherwise the result of 0x00472270 (writes EAX on all paths; not leaky). The count slot, slot 21 and slot 1 targets are not leaky for any class
// (tools/audit_callee_eax.py), their EAX is consumed (compared, dereferenced, OR-ed) and never returned.
// R2: the iterator buffer is 12 bytes (`sub esp,0xC`, `lea eax,[esp+4]` is its start): the local array has 3 dwords, the mock writes all of them.
// Crash path kept (page 0 cannot be mapped in the lab): when the list pointer re-read after the count is null the original does `xor eax,eax` and then `mov edi,[eax]` (null read); the volatile
// read below does the same instead of letting the compiler assume it cannot happen. Not driven in the lab.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf247.cpp), full EAX compared incl. the entryEax path. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf247(void* self, uint32_t entryEax) {
    void* list = rdp(self, 0x1F1);
    if (list == nullptr) return entryEax;
    if (h2::vcall<uint32_t>(list, 5) == 0u) return 0u;
    uint32_t it[3];
    list = rdp(self, 0x1F1);
    void* slotp = nullptr;                                                 // EAX = 0 when the re-read list is null (original: `xor eax,eax` before the test)
    if (list != nullptr) {
        h2::vcall<uint32_t>(list, 18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)));
        list = rdp(self, 0x1F1);
        slotp = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(list, 21, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)))));
    }
    void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(*static_cast<volatile uint32_t*>(slotp)));      // mov edi,[eax] (null read crashes like the original)
    const uint32_t flags = h2::vcall<uint32_t>(e, 1);
    wr<uint32_t>(self, 0x105, rd<uint32_t>(self, 0x105) | flags);
    return h2::callThis<uint32_t>(0x00472270, rdp(self, 0x1F5), e);
}

} // namespace h2::impl
