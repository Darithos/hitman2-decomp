// FUN_004d23b0 -- 0x004D23B0 (elevator.cpp) -- walks the entry list embedded at this+0x1EA and, for every entry, calls virtual slot 71 of the owner object [this+0x6E] with (entry, *word, [this+0x2A4]).
//
//   uint32_t __thiscall FUN_004d23b0(void* this, uint16_t* pw);   // RET 4; EAX = see below
//
//   v = [this+0x2A4];  if (v == 0) return v (= 0);
//   list = this + 0x1EA;  if (list == 0) return v;                 // (dead: needs this == 0xFFFFFE16; the original tests it with `lea esi,[edi+0x1ea] ; test esi,esi ; jz`)
//   list.vf18(&it);  r = list.vf20(&it);  if (it[0] == 0) return r;                       // slots 18 (+0x48, begin) / 20 (+0x50, next): one argument = the 12-byte iterator local `it`
//   do { [this+0x6E].vf71(r, (uint32_t)*pw, [this+0x2A4]);        // slot 71 (+0x11C): THREE arguments (pushed: [this+0x2A4], word, r), result ignored; `*pw` and the two fields are re-read each round
//        r = list.vf20(&it);  } while (it[0] != 0);
//   return r;                                                      // the last slot-20 result
// Vtables: none stored here; slot numbers = (call offset)/4; receivers: the embedded list at this+0x1EA (a ZLinkedList-like class) and the owner object [this+0x6E]: "receiver unknown slot 71 / 18 / 20".
//
// EAX AT THE RET (callee-EAX rule): the slot-20 results reach EAX, so slots 18 / 20 are called through a naked thunk (VEax1) that enters the callee with the original's EAX: slot 18: the vtable pointer
// [list] (`mov eax,[esi]`), the first slot 20: &it (`lea eax,[esp+8]`), the slot 20 of the loop: the vtable pointer. R2: `it` is 12 bytes (frame `sub esp,0xC`), volatile (the callee writes it[0]).
// Verified in tests/lab/FUN_004d23b0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov edx, [ecx] ; mov eax, eaxIn ; push arg ; call [edx + slotOff]   -- a virtual call with one stack argument (RET 4) that enters with the original's EAX.
__declspec(naked) uint32_t __stdcall FUN_004d23b0_VEax1(uint32_t /*obj*/, uint32_t /*slotOff*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
inline uint32_t A(const volatile void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_004d23b0(void* self, void* /*edx*/, void* pw) {
    volatile uint32_t it[3];                                        // the iterator local (12 bytes)
    const uint32_t v = h2::rd<uint32_t>(self, 0x2A4);
    if (v == 0u) return v;
    const uint32_t list = A(self) + 0x1EAu;
    if (list == 0u) return v;
    FUN_004d23b0_VEax1(list, 0x48, A(it), h2::rd<uint32_t>(reinterpret_cast<void*>(list), 0));
    uint32_t r = FUN_004d23b0_VEax1(list, 0x50, A(it), A(it));
    if (it[0] == 0u) return r;
    do {
        h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 71, r, static_cast<uint32_t>(h2::rd<uint16_t>(pw, 0)), h2::rd<uint32_t>(self, 0x2A4));
        r = FUN_004d23b0_VEax1(list, 0x50, A(it), h2::rd<uint32_t>(reinterpret_cast<void*>(list), 0));
    } while (it[0] != 0u);
    return r;
}

} // namespace h2::impl
