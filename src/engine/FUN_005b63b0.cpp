// FUN_005b63b0 -- 0x005B63B0 -- iozip.cpp: release the three owned buffers of an object (each: release the block, clear the pointer and the two fields before it), tell the owner object to
// release this object's handle, clear a flag byte and destroy the sub-object.
//
//   uint32_t __thiscall FUN_005b63b0(void* this);        // plain RET, no stack argument; EAX = the result of the LAST virtual call (see below), not a bool
//
//   for each of (ptr, f1, f2) in { (0x4E, 0x4A, 0x46), (0x5A, 0x56, 0x52), (0x66, 0x62, 0x5E) }:
//       if (this[ptr] != 0) { operator_delete(this[ptr]); this[ptr] = 0; this[f1] = 0; this[f2] = 0; }      // allocator = [[0x006643CC]] (.rdata cell -> global 0x006A8C58), re-read each time;
//                                                                                                           //   non-null: alloc->vf3(p) (`call [vtable+0xC]`, one argument, RET 4); null: CRT free 0x005A0D12(p), cdecl
//   r = this[0x15]->vf1(this[0x11]);                     // `mov ecx,[esi+0x15] ; mov edx,[esi+0x11] ; mov eax,[ecx] ; push edx ; call [eax+4]`  (unchecked pointer)
//   this[8] = 0 (byte);
//   if (this[0x6A] != 0) { r = this[0x6A]->vf0(1); this[0x6A] = 0; }      // scalar deleting destructor, `push 1 ; call [eax]`
//   return r;
//
// EAX rule: the function's EAX is the result of one of the two virtual calls and their callees may leave EAX untouched; both calls go through naked thunks with EAX = the vtable pointer
// (`mov eax,[ecx]`, still in EAX at the call), the lab mocks are naked pass-throughs. Receivers: unknown classes (`receiver unknown slot 1 / 0 / 3`; each pops its one argument, the original
// does not rebalance). Globals: 0x006A8C58 read (pointer fixture in the test). Verified in the function lab (tests/lab/FUN_005b63b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* FUN_005b63b0_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// mov ecx,obj ; mov edx,arg ; mov eax,[ecx] ; push edx ; call [eax+4]
__declspec(naked) uint32_t __stdcall FUN_005b63b0_Call1(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov ecx, [esp + 4]
        mov edx, [esp + 8]
        mov eax, [ecx]
        push edx
        call dword ptr [eax + 4]
        ret 8
    }
}
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; call [eax]
__declspec(naked) uint32_t __stdcall FUN_005b63b0_Dtor(void* /*obj*/) {
    __asm {
        mov ecx, [esp + 4]
        mov eax, [ecx]
        push 1
        call dword ptr [eax]
        ret 4
    }
}
inline void FUN_005b63b0_Free(uint32_t p) {
    void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (a != nullptr) h2::vcall<uint32_t>(a, 3, p);
    else h2::callCdecl<uint32_t>(0x005A0D12, p);
}
} // namespace

uint32_t __fastcall FUN_005b63b0(void* self, void* /*edx*/) {
    uint32_t p = h2::rd<uint32_t>(self, 0x4E);
    if (p != 0u) {
        FUN_005b63b0_Free(p);
        h2::wr<uint32_t>(self, 0x4E, 0u);
        h2::wr<uint32_t>(self, 0x4A, 0u);
        h2::wr<uint32_t>(self, 0x46, 0u);
    }
    p = h2::rd<uint32_t>(self, 0x5A);
    if (p != 0u) {
        FUN_005b63b0_Free(p);
        h2::wr<uint32_t>(self, 0x5A, 0u);
        h2::wr<uint32_t>(self, 0x56, 0u);
        h2::wr<uint32_t>(self, 0x52, 0u);
    }
    p = h2::rd<uint32_t>(self, 0x66);
    if (p != 0u) {
        FUN_005b63b0_Free(p);
        h2::wr<uint32_t>(self, 0x66, 0u);
        h2::wr<uint32_t>(self, 0x62, 0u);
        h2::wr<uint32_t>(self, 0x5E, 0u);
    }
    void* const owner = h2::rdp(self, 0x15);
    const uint32_t arg = h2::rd<uint32_t>(self, 0x11);
    uint32_t r = FUN_005b63b0_Call1(owner, arg);
    void* const sub = h2::rdp(self, 0x6A);
    h2::wr<uint8_t>(self, 8, 0);
    if (sub != nullptr) {
        r = FUN_005b63b0_Dtor(sub);
        h2::wr<uint32_t>(self, 0x6A, 0u);
    }
    return r;
}

} // namespace h2::impl
