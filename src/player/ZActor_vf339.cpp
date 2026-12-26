// ZActor vtable slot 339 -- 0x00464980 -- "enter" counter: increment the nesting counter at this+0x557 and, on the 0 -> 1 transition, switch the actor's geometry flag handling and tell the
// helper object at g_pSysInterface+0x189C.
//
//   uint32_t __thiscall ZActor_vf339(ZActor* this);                  // plain RET; EAX see below
//
// old = this->0x557 (unaligned dword); this->0x557 = old + 1;
// if (old != 0) return old;                                         // EAX = the OLD counter value (non-zero)
// flags = [this->0x08 + 0x3C];                                      // EAX = flags
// if (!(flags & 0x800)) this.vf48(0);                              // call [vtable+0xC0], 1 stack arg; EAX = its result (the vtable pointer at the call)
// helper = [[0x006A8C64] + 0x189C];                                 // g_pSysInterface (global POINTER, unchecked); the helper may be null
// if (helper) helper.vf32(this);                                    // call [vtable+0x80], 1 stack arg (RET 4)
// return EAX;                                                       // = result of the last virtual call, else the result of vf48, else the flags
// EAX AT THE RET / callee-EAX: the function never returns the caller's EAX (`mov eax,[esi+0x557]` comes first). On the 0 -> 1 path EAX is whatever the last executed instruction chain left:
// the flags dword, the result of vf48 (ZActor_vf048 0x004654A0 reads AL and may return after the callee 0x0043D200, so it can leave EAX untouched: entered with EAX = the vtable
// pointer), and the result of the helper's vf32 (unknown class, entered with EAX = that value). Both virtual calls therefore go through a naked thunk that preloads ECX and EAX like the
// original, and the result of each is returned when it is the last one.
// Global read: 0x006A8C64 (pointer, used unchecked). Verified in the function lab (tests/lab/ZActor_vf339.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActor_vf339_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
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
uintptr_t slotFn(uint32_t vtable, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), slot * 4));
}
} // namespace

uint32_t __fastcall ZActor_vf339(void* self, void* /*edx*/) {
    const uint32_t old = h2::rd<uint32_t>(self, 0x557);
    h2::wr<uint32_t>(self, 0x557, old + 1);
    if (old != 0) return old;
    uint32_t eax = h2::rd<uint32_t>(h2::rdp(self, 8), 0x3C);
    if ((eax & 0x800u) == 0) {
        eax = h2::rd<uint32_t>(self, 0);                                               // mov eax,[esi]: the vtable pointer is EAX at the call
        eax = ZActor_vf339_CallEax1(slotFn(eax, 48), ptrBits(self), eax, 0u);
    }
    void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (helper) {
        const uint32_t vt = h2::rd<uint32_t>(helper, 0);
        eax = ZActor_vf339_CallEax1(slotFn(vt, 32), ptrBits(helper), eax, ptrBits(self));
    }
    return eax;
}

} // namespace h2::impl
