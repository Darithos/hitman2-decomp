// ZCollisionBox_SetPushBox -- 0x0060EC20 -- (zcollisionbox.cpp) stores the push box: sets the flag byte this+0x98 = 1, copies the vector at a3 (3 dwords) to this+0x8C..0x94, calls
// 0x006126B0 (this, this+0x80, a2) and then FUN_006128a0 three times: (this+0x74 <- a1+0x18), (this+0x68 <- a1+0x0C), (this+0x5C <- a1).
//
//   uint32_t __thiscall ZCollisionBox::SetPushBox(void* this, const void* a1, const void* a2, const void* a3);      // RET 0xC (three stack arguments; MSVC order a1 = [esp+4], a2, a3 = [esp+0xC])
//
//   *(uint8_t*)(this+0x98) = 1;  [this+0x8C] = [a3]; [this+0x90] = [a3+4]; [this+0x94] = [a3+8];                     (the dword reads of a3 are interleaved with the writes exactly as below)
//   0x006126B0.thiscall(this, this+0x80, a2)                  // RET 8, result ignored (EAX is overwritten by the next `lea eax,[edi+0x18]`)
//   0x006128A0.thiscall(this, this+0x74, a1+0x18)             // RET 8, x87, NEVER writes EAX: EAX here = a1+0x18 (`lea eax,[edi+0x18]`)
//   0x006128A0.thiscall(this, this+0x68, a1+0x0C)             // EAX here = this+0x68 (`lea eax,[esi+0x68]`)
//   0x006128A0.thiscall(this, this+0x5C, a1)                  // EAX here = the previous call's result (it passes EAX through); EAX AT THE RET = this call's result
//
// EAX: the result of the LAST call 0x006128A0 (callee-EAX rule: that callee never writes EAX, so it returns the EAX it was entered with: this+0x68, or whatever the mocked/real 2nd call left). The three
// 0x006128A0 calls go through a naked preload thunk (ECX, EAX, two stack arguments; the direct call is resolved through h2::resolveCall so the lab can mock it); the lab mock is a naked pass-through.
// Verified in the function lab (tests/lab/ZCollisionBox_SetPushBox.cpp). Not hooked into the game. Callers: ClassCommand 0x0045CFF3 / 0x0045D278, MovementControl 0x0045E0B7 (`call 0x0060EC20` after pushes of 3 args).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl SPB_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall SPB_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call SPB_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// ecx = ecxv ; eax = eaxIn ; push inp ; push outp ; call 0x006128A0 (RET 8)  -> the callee's EAX
__declspec(naked) uint32_t __stdcall SPB_Call6128a0(uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*outp*/, uint32_t /*inp*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push 0x006128A0
        call SPB_ResEdx
        call edx
        ret  16
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZCollisionBox_SetPushBox(void* self, void* /*edx*/, const void* a1, const void* a2, const void* a3) {
    h2::wr<uint8_t>(self, 0x98, 1);
    h2::wr<uint32_t>(self, 0x8C, h2::rd<uint32_t>(a3, 0));
    const uint32_t y = h2::rd<uint32_t>(a3, 4);
    h2::wr<uint32_t>(self, 0x90, y);
    const uint32_t z = h2::rd<uint32_t>(a3, 8);
    h2::wr<uint32_t>(self, 0x94, z);
    h2::callThis<uint32_t>(0x006126B0, self, static_cast<const void*>(static_cast<const uint8_t*>(self) + 0x80), a2);
    SPB_Call6128a0(P(self), P(static_cast<const uint8_t*>(a1) + 0x18), P(static_cast<const uint8_t*>(self) + 0x74), P(static_cast<const uint8_t*>(a1) + 0x18));
    const uint32_t r2 = SPB_Call6128a0(P(self), P(static_cast<const uint8_t*>(self) + 0x68), P(static_cast<const uint8_t*>(self) + 0x68), P(static_cast<const uint8_t*>(a1) + 0x0C));
    return SPB_Call6128a0(P(self), r2, P(static_cast<const uint8_t*>(self) + 0x5C), P(a1));
}

} // namespace h2::impl
