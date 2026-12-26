// FUN_0053ea00 -- 0x0053EA00 -- ingamemap.cpp (module guess): slot 82 of the vtable 0x0065B258 (the vtable the constructor at 0x005427F7 stores:
// `mov dword ptr [esi],0x0065B258`; slot = (0x0065B3A0 - 0x0065B258) / 4 = 82). Calls 0x00455290(this) (thiscall, plain RET), builds an identity
// transform on the stack with 0x005C2BE0 (thiscall ctor, plain RET: writes the 9 dwords +0x00..+0x20, 1.0f on the diagonal) and a zero 3-vector, and
// returns this->vf32(&transform, &vector) (+0x80, slot 32 of the same vtable; RET 8).
// Census r1225 (no Ghidra function); referenced only by the vtable slot (no direct caller).
//
//   uint32_t __thiscall FUN_0053ea00(void* this);   // plain RET, no stack argument; ECX read first
//
// EAX AT THE RET: vf32's EAX. Callee-EAX rule: vf32 is called through the naked thunk FUN_0053ea00_Vf32 that enters it with the original's EAX (the
// vtable pointer, `mov eax,[esi]`) and EDX (= &transform, `lea edx,[esp+0x14]`), so a slot that leaves EAX / reads EDX sees what it sees in the original.
// vf32's pop count: 2 dwords, from the original's frame (after the call: `pop esi ; add esp,0x30 ; ret` balance only if both pushes were popped) and the
// slot target in vtable 0x0065B258 (0x0043D160: `mov ecx,[ecx+8] ; jmp 0x005BC970`, which reads [esp+0x44] / [esp+0x48] after a 0x40-byte frame).
// Frame: the original's 0x30 bytes = the vector (frame+0x00, 12 bytes) directly below the transform (frame+0x0C, 0x24 bytes); kept as one struct with the
// same layout, so the callee sees the same neighbourhood. No frame byte is passed uninitialised (the ctor writes all 0x24 bytes, the vector is zeroed).
// Verified in the function lab (tests/lab/FUN_0053ea00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
struct FUN_0053ea00_Frame {
    uint32_t vec[3];        // frame+0x00
    uint8_t xform[0x24];    // frame+0x0C
};
// thunk: ECX = this, EDX = the value for EAX (the vtable pointer); calls [EAX+0x80](a1, a2) with EDX = a1 like the original
__declspec(naked) uint32_t __fastcall FUN_0053ea00_Vf32(void* /*self*/, uint32_t /*eaxv*/, void* /*a1*/, void* /*a2*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [esp + 4]
        push dword ptr [esp + 8]
        push edx
        call dword ptr [eax + 80h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0053ea00(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00455290, self);
    FUN_0053ea00_Frame f;
    h2::callThis<uint32_t>(0x005C2BE0, f.xform);
    const uint32_t vtbl = h2::rd<uint32_t>(self, 0);
    f.vec[0] = 0;
    f.vec[1] = 0;
    f.vec[2] = 0;
    return FUN_0053ea00_Vf32(self, vtbl, f.xform, f.vec);
}

} // namespace h2::impl
