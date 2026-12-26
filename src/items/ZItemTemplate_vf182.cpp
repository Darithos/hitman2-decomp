// ZItemTemplate vtable slot 182 -- 0x00472EA0 -- is there an entry with key `key` in the list at this+0x70 (and, when `name` is given, whose geometry's name equals `name`)?
//
//   uint32_t __thiscall ZItemTemplate_vf182(ZItemTemplate* this, uint32_t key, const char* name);          // RET 8; EAX = bool in AL, bits 8..31 = see below
//
// list = this->0x70;  if (list == 0) return entryEax & ~0xFF;                 // `xor al,al` with EAX untouched: the CALLER's EAX bits 8..31 (entryEax)
// list->vf18(&it);                                                            // vtable +0x48; it = 12-byte iterator local (the original's `sub esp,12`)
// item = this->0x70->vf21(&it);                                               // vtable +0x54 (list re-read); EAX at the call = vtable pointer of the list
// for (; item != 0; item = this->0x70->vf21(&it)) {                           // later calls: EAX at the call = the address of the iterator local (`lea eax,[esp+0xc]`)
//     if (item->0 != key) continue;
//     if (name == 0) return (item & ~0xFF) | 1;                               // `mov al,1`: EAX bits 8..31 = the item pointer
//     g = 0x00424330([g_pSysInterface]->0x98, item->4);                       // GeomRefToPtr, __thiscall, 1 stack arg (full EAX on every path)
//     if (g == 0) continue;
//     s = g->4;  if (s == 0) s = 0x00684A94;                                  // address of a global (a default string)
//     if (0x00619070(name, s) == 0) return 1;                                 // cdecl (two args, caller cleans up): a string compare, EAX = 0 -> AL = 1, bits 8..31 = 0
// }
// return 0;                                                                   // `xor al,al` with EAX = 0 (the vf21 result)
//
// EAX AT THE RET: besides the AL value it is entryEax (list == 0), the vf21 result (the item pointer, bits 8..31) or 0. vf21 is a virtual method of an unknown class and may return without
// writing EAX; then the value that reaches the tests is the one the original had at the call: the list's vtable pointer at the first call, the address of its iterator local at the later ones
// = entry ESP - 12 (when it is returned as the item, the original reads the item's fields from that very memory = its iterator; the reimplementation reads its own `it` then) (frame: sub esp,12 ; push ebx ; push esi ; push edi). Both go through a naked thunk that preloads ECX and EAX; the stack address is `_AddressOfReturnAddress() - 12` (junk
// for any caller, relation to the entry ESP exact; the lab checks it relative to the entry ESP, see ZItemTemplateContainer_vf192). 0x00619070 writes the full EAX on every path
// (movsx eax,al / sbb eax,eax ... ); 0x00424330 as everywhere.
// Global read: 0x006A8C64 (pointer, once). Address-of: 0x00684A94. Verified in the function lab (tests/lab/ZItemTemplate_vf182.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ItemTemplateVf182_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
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
const void* bitsPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZItemTemplate_vf182(void* self, uint32_t entryEax, uint32_t key, const void* name) {
    const uint32_t itAddrEax = ptrBits(_AddressOfReturnAddress()) - 12u;     // EAX the original has at the later vf21 calls: `lea eax,[esp+0xc]` (its iterator local)
    volatile uint32_t it[3];                                                  // the original's 12-byte frame
    const uint32_t itp = ptrBits(const_cast<uint32_t*>(&it[0]));
    void* list = h2::rdp(self, 0x70);
    if (list == nullptr) return entryEax & 0xFFFFFF00u;
    h2::vcall<uint32_t>(list, 18, itp);
    list = h2::rdp(self, 0x70);
    uint32_t item = ItemTemplateVf182_Call1(slotFn(list, 21), ptrBits(list), h2::rd<uint32_t>(list, 0), itp);
    while (item != 0) {
        // a callee that returns without writing EAX hands back the preloaded address of the iterator local: the memory behind it is the iterator (our local `it`)
        const void* const ip = (item == itAddrEax) ? static_cast<const void*>(const_cast<const uint32_t*>(&it[0])) : bitsPtr(item);
        if (h2::rd<uint32_t>(ip, 0) == key) {
            if (name == nullptr) return (item & 0xFFFFFF00u) | 1u;
            const uint32_t ref = h2::rd<uint32_t>(ip, 4);
            const uint32_t g = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
            if (g != 0) {
                uint32_t s = h2::rd<uint32_t>(bitsPtr(g), 4);
                if (s == 0) s = ptrBits(h2::gaddr(0x00684A94));
                if (h2::callCdecl<uint32_t>(0x00619070, name, bitsPtr(s)) == 0) return 1u;
            }
        }
        list = h2::rdp(self, 0x70);
        item = ItemTemplateVf182_Call1(slotFn(list, 21), ptrBits(list), itAddrEax, itp);
    }
    return 0u;
}

} // namespace h2::impl
