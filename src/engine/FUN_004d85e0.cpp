// FUN_004d85e0 -- 0x004D85E0 (sniper.cpp) -- searches the entry list of the owned object for `key` (a handle) and, when it is not found, calls virtual slot 129 of the owner object with `key`.
//
//   uint32_t __thiscall FUN_004d85e0(void* this, uint32_t key);   // RET 4; EAX = key when found, else the EAX of the slot-129 call (see below)
//
//   obj = [this+0x6E]; list = [obj+0x18];                          // [this+0x6E] and [..+0x18] are RE-READ before every use
//   if (list != 0) { list.vf18(&it);  r = [[this+0x6E]+0x18].vf20(&it);            // slots 18 (+0x48, begin) / 20 (+0x50, next), one argument = the 12-byte iterator local `it` at the frame base
//                    if (it[0] != 0) { for (;;) { if (r == key) return r;          // `cmp eax,edi ; jz end`
//                                                 r = [[this+0x6E]+0x18].vf20(&it);   if (it[0] == 0) break; } } }
//   return [this+0x6E].vf129(key);                                  // slot 129 (+0x204), one argument, plain `call [edx+0x204]`, result = EAX at the ret
// Vtables: none stored by this function (the receivers are the list object [[this+0x6E]+0x18] and the owner [this+0x6E]); slot numbers = (call offset)/4, receiver classes unknown ("receiver unknown slot 18/20/129").
//
// EAX AT THE RET (callee-EAX rule): every virtual call goes through a naked thunk (VEax1) that enters the callee with the original's EAX: slot 18 / 20: &it (`lea eax,[esp+8]` right before the push);
// slot 129: the EAX of the path (obj = [this+0x6E] when the list is null, else the last slot-20 result). R2: `it` is 12 bytes (the frame `sub esp,0xC`), declared volatile (the callee writes it[0]).
// Verified in tests/lab/FUN_004d85e0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov edx, [ecx] ; mov eax, eaxIn ; push arg ; call [edx + slotOff]   -- a virtual call with one stack argument (RET 4) that enters with the original's EAX.
__declspec(naked) uint32_t __stdcall FUN_004d85e0_VEax1(uint32_t /*obj*/, uint32_t /*slotOff*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall FUN_004d85e0(void* self, void* /*edx*/, uint32_t key) {
    volatile uint32_t it[3];                                        // the iterator local (the original's frame base, 12 bytes)
    uint32_t eaxAtCall = h2::rd<uint32_t>(self, 0x6E);              // `mov eax,[esi+0x6e]`
    const uint32_t list0 = h2::rd<uint32_t>(h2::rdp(self, 0x6E), 0x18);
    if (list0 != 0u) {
        FUN_004d85e0_VEax1(list0, 0x48, A(it), A(it));
        uint32_t r = FUN_004d85e0_VEax1(h2::rd<uint32_t>(h2::rdp(self, 0x6E), 0x18), 0x50, A(it), A(it));
        eaxAtCall = r;
        if (it[0] != 0u) {
            for (;;) {
                if (r == key) return r;
                r = FUN_004d85e0_VEax1(h2::rd<uint32_t>(h2::rdp(self, 0x6E), 0x18), 0x50, A(it), A(it));
                eaxAtCall = r;
                if (it[0] == 0u) break;
            }
        }
    }
    return FUN_004d85e0_VEax1(h2::rd<uint32_t>(self, 0x6E), 0x204, key, eaxAtCall);
}

} // namespace h2::impl
