// ZPlayer vtable slot 325 -- 0x0045F510 -- "set/clear a hand item": depending on the hand list (this->vf312) either forward to this->vf271 with a fixed code, or convert the object
// argument to a geom reference and pass it to this->vf316, then call the object's vf171.
//
//   uint32_t __thiscall ZPlayer_vf325(ZPlayer* this, void* obj, uint8_t flag);       // RET 8; EAX = the result of the LAST call made (see below)
//
// r = this->vf312();                                          // [this]+0x4E0, ZLNKWHANDS (a tail jmp into a list object), result compared as a full 32-bit EAX
// if (flag == 0 /* only the low BYTE of the stack argument */ && r != 0)
//     return this->vf271(r == 1 ? 6 : 10, 0);                  // [this]+0x43C, RET 8; the call at 0x45F535 has EAX = r (= 1), the one at 0x45F544 EAX = the vtable pointer
// if (obj == 0) return this->vf316(0);                        // [this]+0x4F0, RET 4 (EAX at the call = r); result returned
// engine = [[0x006A8C64] + 0x98];  ref = 0x00424310(engine, obj);                       // __thiscall, RET 4 (jmp to 0x004283E0); the full EAX is passed on
// this->vf316(ref);                                           // result ignored
// return obj->vf171(0, 0);                                    // [obj]+0x2AC, RET 8, `mov eax,[edi]` (EAX = obj's vtable pointer) at the call; result returned
//
// Callee-EAX: this->vf312 / vf271 / vf316 and 0x424310 are non-leaky (ZLNKWHANDS thunks, 0x480990 / 0x516F30, 0x4283E0: checked with the tools/audit_callee_eax.py machinery). The receiver
// of vf171 is the unknown object `obj`: some classes return without writing EAX (ZGROUP_vf131 at 0x486160: `xor al,al; ret 4`), so that last call goes through a naked preload thunk with
// EAX = obj's vtable pointer, exactly as the original has it, and its result is returned unchanged.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZPlayer_vf325.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZPlayer_vf325_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZPlayer_vf325(void* self, void* /*edx*/, void* obj, uint32_t flag) {
    const uint32_t r = h2::vcall<uint32_t>(self, 0x4E0 / 4);
    if (static_cast<uint8_t>(flag) == 0 && r != 0) {
        if (r == 1) return h2::vcall<uint32_t>(self, 0x43C / 4, 6u, 0u);
        return h2::vcall<uint32_t>(self, 0x43C / 4, 0xAu, 0u);
    }
    if (obj == nullptr) return h2::vcall<uint32_t>(self, 0x4F0 / 4, 0u);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine, obj);
    h2::vcall<uint32_t>(self, 0x4F0 / 4, ref);
    const uint32_t objVt = h2::rd<uint32_t>(obj, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(objVt)), 0x2AC);
    return ZPlayer_vf325_CallEax2(static_cast<uintptr_t>(fn), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), objVt, 0u, 0u);
}

} // namespace h2::impl
