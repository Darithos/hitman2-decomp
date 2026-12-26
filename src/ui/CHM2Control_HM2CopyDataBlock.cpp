// CHM2Control_HM2CopyDataBlock -- 0x00533CD0 (gfxhandler_hitman2.cpp; direct callers CopyDataBlock at 0x00534325 / 0x005344E5) -- read the control's three data dwords this+4, this+8,
// this+0xC out of a data block (DBLK, the PS2 name) and step to the next block.
//
//   uint32_t __thiscall CHM2Control_HM2CopyDataBlock(void* this, void* dblk);      // RET 4; EAX = the result of DBLK::NextBlock 0x005BF900
//
//   DBLK::Get(dblk, &this->4,   1);       // 0x005C0240 (a `jmp 0x005C0460`), __thiscall ECX = dblk, 2 stack arguments (pointer first, count 1): RET 8
//   DBLK::Get(dblk, &this->8,   1);
//   r = DBLK::Get(dblk, &this->0xC, 1);   // 0x005C0460: the same routine (the third one is called directly, RET 8); its result is in EAX at the next call
//   return DBLK::NextBlock(dblk);         // 0x005BF900: __thiscall, no stack argument, RET 0
//
// PS2 twin: Get(param_1,this+4,1); Get(param_1,this+8,1); Get(param_1,this+0xc,1); NextBlock(param_1) (the same shape).
// Callee-EAX: 0x005BF900 (NextBlock) returns with only AL written on some paths (`mov al,[edx]` ... `ret` at 0x005BFA0F after a block that never writes EAX), so EAX at the call matters:
// it is the result of the preceding call 0x005C0460, which writes EAX in full on every path (`movzx eax,al` at 0x005C0535 precedes the only ret): the call goes through a naked preload
// thunk with EAX = r. The first two calls' results are dead.
// Verified in the function lab (tests/lab/CHM2Control_HM2CopyDataBlock.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method with NO stack argument (plain RET) that may return without writing EAX
__declspec(naked) uint32_t __stdcall CHM2Control_HM2CopyDataBlock_Call0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall CHM2Control_HM2CopyDataBlock(void* self, void* /*edx*/, void* dblk) {
    const uint8_t* const base = static_cast<const uint8_t*>(self);
    h2::callThis<uint32_t>(0x005C0240, dblk, ptrBits(base + 4), 1u);
    h2::callThis<uint32_t>(0x005C0240, dblk, ptrBits(base + 8), 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0460, dblk, ptrBits(base + 0xC), 1u);
    return CHM2Control_HM2CopyDataBlock_Call0(h2::resolveCall(0x005BF900), ptrBits(dblk), r);
}

} // namespace h2::impl
