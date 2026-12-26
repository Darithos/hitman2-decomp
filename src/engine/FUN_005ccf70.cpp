// FUN_005ccf70 -- 0x005CCF70 -- destructor body of the zrunmatposanim.cpp node tree (stores its own vtable 0x0065F6F4 into [this]; the tree's sink object is the pointer at this+0x1D, unaligned): while the
// first node (this+4) is neither the sentinel (this+8) nor 0 it erases that node with 0x005CCE50 (__thiscall on this, one stack argument = the node, RET 4; returns the next node) and hands the result
// to the sink through its virtual slot 8 (`call [edi+0x20]`, edi = the sink's vtable pointer read BEFORE the erase call; ECX = the sink pointer re-read AFTER it); then, when the sink pointer is not null,
// calls the sink's slot 0 (`push 1 ; call [edx]`, the scalar deleting destructor).
//
//   uint32_t __thiscall FUN_005ccf70(void* this);       // plain RET, no stack argument
//   EAX AT THE RET: sink == null: the last `[this+4]` value read at the loop test (= [this+8] or 0, never written afterwards); sink != null: the result of the slot-0 call, which can leave EAX untouched on some
//   paths (callee-EAX rule): called through a naked preload thunk that enters the callee with EAX = that last `[this+4]` value.
//
// Receiver of slots 8 and 0: the object at this+0x1D, class unknown (receiver unknown slot 8 / slot 0). Both calls push one argument and the original epilogue relies on the callee popping exactly that
// (a plain `ret` follows), so the receiver's slots must pop 4 for the original to work at all; the wrappers below assume the same, one call each.
// pad 0x005CCF7A (6 bytes: `lea ebx,[ebx]`, loop alignment filler, executed once on the way into the loop): not reproduced in the C++ (reported).
// Verified in the function lab (tests/lab/FUN_005ccf70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_005ccf70_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// mov ecx,obj ; mov eax,<EAX at the call> ; mov edx,[ecx] ; push 1 ; call [edx] (slot 0) ; ret   -- cdecl(obj, eaxPre)
__declspec(naked) uint32_t __cdecl FUN_005ccf70_CallDelete(void* /*obj*/, uint32_t /*eaxPre*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push 1
        call dword ptr [edx]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005ccf70(void* self, void* /*edx*/) {
    using h2::rd;
    h2::wr<uint32_t>(self, 0, 0x0065F6F4u);                                        // vtable stored
    uint32_t eax;
    for (;;) {
        eax = rd<uint32_t>(self, 4);
        if (eax == rd<uint32_t>(self, 8)) break;
        if (eax == 0) break;
        const void* sink = h2::rdp(self, 0x1D);
        const uint32_t vt = rd<uint32_t>(sink, 0);                                 // edi = [sink]
        const uint32_t next = h2::callThis<uint32_t>(0x005CCE50, self, eax);       // push eax ; mov ecx,esi ; call 0x005CCE50 (RET 4)
        sink = h2::rdp(self, 0x1D);                                                // ecx = [esi+0x1D] re-read
        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x20))(sink, next);   // call [edi+0x20]
    }
    const void* const sink = h2::rdp(self, 0x1D);
    if (sink == nullptr) return eax;
    return FUN_005ccf70_CallDelete(const_cast<void*>(sink), eax);                  // push 1 ; call [edx]  (slot 0)
}

} // namespace h2::impl
