// ZAllocMany vtable slot 82 -- 0x0045FF80 -- allocate two pointer arrays sized from this->0x5C, then walk a linked list of the engine's and fill both arrays; or tail-jump to slot 11.
//
//   uint32_t __thiscall ZAllocMany_vf082(ZAllocMany* this);        // RET 0 (slot 11's target 0x0043B950 -> 0x005BB160 is RET 0); EAX: see below
//
//   n = this->0x5C;                                                // EAX
//   if (n == 0) return 0;                                          // `jz 0x46000E`, EAX = n = 0
//   if (this->0x72 != 0)                                           // byte
//       return this.vf11();                                        // `mov edx,[esi]; mov ecx,esi; jmp [edx+0x2C]`: tail jump, no args, EAX = n (non-zero) at the jump
//   this->0x64 = 0x004DFA10(n << 2);                               // __cdecl allocator (the two calls share one `add esp,8`), the value is stored BEFORE the next call
//   this->0x68 = 0x004DFA10(this->0x5C << 2);                      // this->0x5C is RE-READ for this size and again for the next store
//   this->0x60 = this->0x5C;                                       // third read of this->0x5C
//   key = *(uint32_t*)(this + 0x73);                               // unaligned dword
//   list = 0x00424330([[0x006A8C64] + 0x98], key);                 // __thiscall RET 4 (`mov ecx,[ecx+4]; jmp 0x00428470`), EAX at the call = key
//   if (list == 0) return 0;
//   node = list->0x50;  if (node == 0) return list;                // EAX = list (non-zero)
//   for (off = 0; node != 0; off += 4, node = node->0x60) {
//       item = node->0x54;
//       *(uint32_t*)(this->0x64 + off) = item;                     // this->0x64 re-read for every item
//       item->0x6C = this;
//       r = 0x00424310([[0x006A8C64] + 0x98], item);               // __thiscall RET 4; EAX at the call = [0x006A8C64] (the global's value, `mov eax,[0x6A8C64]` just before)
//       *(uint32_t*)(this->0x68 + off) = r;                        // this->0x68 re-read
//   }
//   return r;                                                      // EAX = the LAST 0x00424310 result (nothing overwrites it before the `ret`)
//
// EAX / callee-EAX: every return value above is exactly what the original leaves in EAX: 0, 0, `list`, the slot-11 target's EAX, or the last 0x00424310 result. 0x00424310 /
// 0x00424330 write EAX on every path (audit_callee_eax: not leaky), the slot-11 target 0x0043B950 (jmp 0x005BB160) too, but all three calls go through naked thunks that load
// ECX and EAX like the original anyway (the thunks are cheap and keep the lab test able to see a missing preload).
// Slot 11 targets (data/vtables_raw.json): ZAllocMany only holds this function; slot 11 = 0x0043B950 (RET 0 via 0x005BB160, read from the exe).
// Not checkable by the lab: the real allocator's behaviour (0x004DFA10 returns the engine allocator's pointer or the CRT malloc), the list/array sizes (the original writes one
// array element per list node without a bound: the lab keeps the lists within the arrays), and the register state at the calls (EDX).
// Global read: 0x006A8C64 (pointer) twice per list item and once before 0x00424330.
// Verified in the function lab (tests/lab/ZAllocMany_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee without stack arguments (RET 0)
__declspec(naked) uint32_t __stdcall ZAllocMany_vf082_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// ONE stack argument (RET 4 callee)
__declspec(naked) uint32_t __stdcall ZAllocMany_vf082_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZAllocMany_vf082(void* self, void* /*edx*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x5C);
    if (n == 0) return 0u;
    if (h2::rd<uint8_t>(self, 0x72) != 0) return ZAllocMany_vf082_CallEax0(slotFn(self, 11), ptrBits(self), n);

    const uint32_t a1 = h2::callCdecl<uint32_t>(0x004DFA10, n << 2);
    const uint32_t size2 = h2::rd<uint32_t>(self, 0x5C) << 2;
    h2::wr<uint32_t>(self, 0x64, a1);
    const uint32_t a2 = h2::callCdecl<uint32_t>(0x004DFA10, size2);
    const uint32_t count = h2::rd<uint32_t>(self, 0x5C);
    h2::wr<uint32_t>(self, 0x68, a2);
    const uint32_t key = h2::rd<uint32_t>(self, 0x73);
    h2::wr<uint32_t>(self, 0x60, count);
    const void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t list = ZAllocMany_vf082_CallEax1(h2::resolveCall(0x00424330), ptrBits(eng), key, key);
    if (list == 0) return 0u;
    void* node = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(list)), 0x50);
    if (node == nullptr) return list;

    uint32_t r = 0;
    uint32_t off = 0;
    do {
        const uint32_t item = h2::rd<uint32_t>(node, 0x54);
        h2::wr<uint32_t>(h2::rdp(self, 0x64), off, item);
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(item)), 0x6C, ptrBits(self));
        void* const sys = h2::gp(0x006A8C64);
        const void* const eng2 = h2::rdp(sys, 0x98);
        r = ZAllocMany_vf082_CallEax1(h2::resolveCall(0x00424310), ptrBits(eng2), ptrBits(sys), item);
        h2::wr<uint32_t>(h2::rdp(self, 0x68), off, r);
        node = h2::rdp(node, 0x60);
        off += 4;
    } while (node != nullptr);
    return r;
}

} // namespace h2::impl
