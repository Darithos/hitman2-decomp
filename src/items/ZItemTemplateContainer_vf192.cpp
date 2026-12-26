// ZItemTemplateContainer vtable slot 192 -- 0x00478C80 -- does the item list at this+0x7C contain the geometry reference that `obj` names?
//
//   uint32_t __thiscall ZItemTemplateContainer_vf192(ZItemTemplateContainer* this, ZItem* obj);          // RET 4; EAX = bool in AL, bits 8..31 = see below
//
// ref = 0x00424310([g_pSysInterface]->0x98, obj->vf177());                    // GeomPtrToRef (__thiscall, 1 stack arg); vtable +0x2C4 of obj, no stack arg; global pointer used unchecked
// list = this->0x7C;  if (list == 0) return (ref & ~0xFF);                    // `xor al,al`: EAX = ref with AL cleared
// list->vf18(&it);                                                            // vtable +0x48, it = 12-byte iterator local (bottom of the original's 12-byte frame)
// item = this->0x7C->vf20(&it);                                               // vtable +0x50 (list re-read); returns the item in EAX and advances/validates `it`
// while (it[0] != 0) {                                                        // `mov ecx,[esp+8] ; test ecx,ecx`
//     if (item == ref) return (item & ~0xFF) | 1;                             // `mov al,1`, EAX bits 8..31 = item = ref
//     item = this->0x7C->vf20(&it);                                           // list re-read each time
// }
// return (item & ~0xFF);                                                      // `xor al,al`
//
// EAX AT THE RET: AL = 0/1 and bits 8..31 = the EAX of the last vf20 call (or ref on the early exit). The vf20 callee is a virtual method of an unknown class and may return without writing
// EAX; then the value in EAX is the one the ORIGINAL had at the call: `lea eax,[esp+8]` = the ADDRESS OF THE ITERATOR LOCAL = entry ESP - 12 (frame: sub esp,12 ; push esi ; push edi).
// That is reproduced as `_AddressOfReturnAddress() - 12` (the same technique as ZBloodSpray_vf082: a stack address, junk for any caller, but the relation to the entry ESP is exact); the lab checks
// it relative to the entry ESP of each side. The vf177 call (result passed to 0x00424310) likewise preloads EAX = the vtable pointer of obj (`mov eax,[ecx]`).
// 0x00424310 = `mov ecx,[ecx+4] ; jmp 0x004283E0`: writes the full EAX on every path (`mov eax,[esp+4] ; test ; jnz ; ret 4` returns EAX = 0). Result EDI = ref is kept in a register.
// Global read: 0x006A8C64 (pointer, once). Verified in the function lab (tests/lab/ZItemTemplateContainer_vf192.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method WITHOUT stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ContainerVf192_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push arg ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ContainerVf192_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t slotFn(const void* obj, unsigned slot) {
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4);
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemTemplateContainer_vf192(void* self, void* /*edx*/, void* obj) {
    const uint32_t itAddrEax = ptrBits(_AddressOfReturnAddress()) - 12u;     // EAX the original has at the vf18/vf20 calls: `lea eax,[esp+8]` (its own iterator local)
    volatile uint32_t it[3];                                                  // the original's 12-byte frame
    const uint32_t itp = ptrBits(const_cast<uint32_t*>(&it[0]));
    const uint32_t objBits = ptrBits(obj);
    const uint32_t vfRes = ContainerVf192_Call0(slotFn(obj, 177), objBits, h2::rd<uint32_t>(obj, 0));
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), vfRes);
    void* list = h2::rdp(self, 0x7C);
    if (list == nullptr) return ref & 0xFFFFFF00u;
    h2::vcall<uint32_t>(list, 18, itp);
    list = h2::rdp(self, 0x7C);
    uint32_t item = ContainerVf192_Call1(slotFn(list, 20), ptrBits(list), itAddrEax, itp);
    while (it[0] != 0) {
        if (item == ref) return (item & 0xFFFFFF00u) | 1u;
        list = h2::rdp(self, 0x7C);
        item = ContainerVf192_Call1(slotFn(list, 20), ptrBits(list), itAddrEax, itp);
    }
    return item & 0xFFFFFF00u;
}

} // namespace h2::impl
