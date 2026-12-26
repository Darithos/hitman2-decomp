// ZWINOBJ vtable slot 110 -- 0x004B9410 -- read the object's properties from a property stream (four int records) and set this+0x1C / +0x94 / +0x24 / +0x20 from them; the last
// record selects (jump table of 16 cases) the value of this+0x20. Then skip the stream record.
//
//   uint32_t __thiscall ZWINOBJ_vf110(ZWINOBJ* this, void* stream);     // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x0047E340(ECX = this, stream)                       (__thiscall, one stack argument, a bare `ret 4`: does nothing; result ignored)
// 0x005C0240(stream, &l8, 1)                           (__thiscall on the stream, RET 8 = `jmp 0x005C0460`: reads ONE int element into the local l8; result ignored)
// 0x005C0240(stream, this+0x1C, 1)                     (the second record goes straight into the object)
// 0x005C0240(stream, &slot, 1)                         `slot` is the CALLER-PUSHED ARGUMENT SLOT of the original (`lea edx,[esp+0x18]` = its own stack argument, value = the stream pointer, dead
//                                                      otherwise): a one-dword buffer that STARTS as the stream pointer and keeps it when the callee writes nothing (a non-int record)
// v = slot (re-read);  if (v > 0xFF /*unsigned*/) { v = 0xFF; slot = 0xFF; }   this+0x94 = (uint8_t)v;     (the clamp stores into the slot too: dead)
// 0x005C0240(stream, &idx, 1)                          (the fourth record: the table index)
// this+0x24 = 1u << (l8 & 31);                         (`mov ecx,[esp+8] ; mov edx,1 ; shl edx,cl`: CL = the low byte of l8, the shift count is taken mod 32)
// switch (idx) (unsigned, 0..15)  this+0x20 = {0x11,0x12,0x14,0x21,0x22,0x24,0x41,0x42,0x44,0x01,0x02,0x04,0x10,0x20,0x40,0x00}[idx];   idx > 15: this+0x20 is NOT written
// return 0x005BF900(stream);                           (__thiscall, ECX = stream, no stack args, plain RET; its EAX stays in EAX at the RET)
//
// LOCALS (R2): l8 (the original's `sub esp,8`: B+8) and idx (B+0xC) are two adjacent dwords of the frame. The original never initialises them: when the stream record is not an int the callee writes
// nothing and the original goes on with stack garbage; this version starts them at 0 (a deliberate difference only in that undefined case; the lab always makes the callee write both).
// EAX AT THE RET: 0x005BF900 may return without writing EAX (when the current record byte is 0xFF it only does `mov al,[edx]`): EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. On every path of the original
// the EAX at that call is idx (`mov eax,[esp+0xC]` is the last write; the table dispatch and the `[esi+0x20]` stores keep it), so the call goes through a naked thunk loading ECX = stream and EAX = idx.
// Verified in the function lab (tests/lab/ZWINOBJ_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZWINOBJ_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
struct ZWINOBJ_vf110_Locals { uint32_t l8; uint32_t idx; };
} // namespace

uint32_t __fastcall ZWINOBJ_vf110(void* self, void* /*edx*/, void* stream) {
    ZWINOBJ_vf110_Locals loc;
    loc.l8 = 0u;
    loc.idx = 0u;
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, &loc.l8, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, t + 0x1C, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, &slot, 1u);
    uint32_t v = *reinterpret_cast<volatile uint32_t*>(&slot);
    if (v > 0xFFu) { v = 0xFFu; slot = v; }
    h2::wr<uint8_t>(self, 0x94, static_cast<uint8_t>(v));
    h2::callThis<uint32_t>(0x005C0240, stream, &loc.idx, 1u);
    const uint32_t cl = *reinterpret_cast<volatile uint32_t*>(&loc.l8);
    const uint32_t idx = *reinterpret_cast<volatile uint32_t*>(&loc.idx);
    h2::wr<uint32_t>(self, 0x24, 1u << (cl & 31u));
    static const uint32_t kVal[16] = {0x11, 0x12, 0x14, 0x21, 0x22, 0x24, 0x41, 0x42, 0x44, 0x01, 0x02, 0x04, 0x10, 0x20, 0x40, 0x00};
    if (idx <= 0xFu) h2::wr<uint32_t>(self, 0x20, kVal[idx]);
    return ZWINOBJ_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), idx);
}

} // namespace h2::impl
