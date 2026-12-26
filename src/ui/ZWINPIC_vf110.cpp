// ZWINPIC vtable slot 110 -- 0x004C4600 -- load a window picture from a stream: base load, then a length-prefixed record block from the allocator, then fix-ups.
//
//   uint32_t __thiscall ZWINPIC_vf110(ZWINPIC* this, ZStream* stream);       // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x004B9410(this, stream);                                                   // __thiscall, 1 stack arg (RET 4); result dead
// uint32_t n = 0;  0x005C0240(stream /*ECX*/, &n, 1);                         // __thiscall, 2 stack args (RET 8; tail jmp to 0x005C0460): reads one dword into n. `n` is the original's own ARGUMENT SLOT
//                                                                             // (`lea eax,[esp+0x10]` + `mov [esp+0x14],0`), so the room is 4 bytes
// alloc = [[[0x006A8C64] + 0x18A0] + 0x18];                                   // g_pSysInterface (global POINTER, used unchecked)
// p = alloc.vf3(n);                                                           // vtable +0xC, 1 stack arg (RET 4); EAX AT THE CALL = the vtable pointer of alloc (`mov eax,[ecx]`)
// c1 = *(uint32_t*)p;  this->0x30 = p + 4;  this->0x34 = c1;  this->0x96 = 1;
// q = p + 4 + c1 * 40;  c2 = *(uint32_t*)q;  this->0x3C = q + 4;  this->0x38 = c2;  this->0x40 = q + 4 + c2 * 4;
// 0x004C46A0(this);                                                           // __thiscall, plain RET; fixes up the pointer table (result dead)
// this.vf131();                                                               // vtable +0x20C (result dead)
// r = this.vf138();                                                           // vtable +0x228; EAX AT THE CALL = the vtable pointer of this (`mov eax,[esi]`)
// this->0x95 = 1;
// return 0x005BF900(stream /*ECX*/);                                          // __thiscall, plain RET; EAX AT THE CALL = r
//
// Globals: 0x006A8C64 (read, pointer, once).
// EAX AT THE RET / callee-EAX: 0x005BF900 does not always write EAX (a 0xFF record byte returns after `mov al,[edx]` only: EAX = (EAX at its entry & 0xFFFFFF00) | 0xFF), and its entry EAX is
// the result of the slot-138 call (nothing touches EAX in between); the slot-138 method is a method of this's class hierarchy and can itself return without writing EAX (then EAX is the vtable pointer
// of this, what the original had at that call). The allocator method behind slot 3 (alloc is a pointer loaded from the sysinterface: any class) can too (then p = the vtable pointer). So the
// calls to slot 3, slot 138 and 0x005BF900 go through naked thunks that preload ECX and EAX like the original; the lab mocks sometimes return their entry EAX unchanged.
// The results of 0x004B9410, 0x005C0240, 0x004C46A0 and of the slot-131 call are dead (EAX is overwritten before the next use).
// Verified in the function lab (tests/lab/ZWINPIC_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- __thiscall callee with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall WinPic110CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall callee without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall WinPic110CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* Ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
inline uintptr_t SlotFn(const void* obj, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(h2::rdp(obj, 0), slot * 4)); }
} // namespace

uint32_t __fastcall ZWINPIC_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004B9410, self, stream);
    uint32_t n[4] = {0u, 0u, 0u, 0u};                                  // only n[0] is the original's slot; spare room for the callee
    h2::callThis<uint32_t>(0x005C0240, stream, static_cast<void*>(n), 1u);
    void* const alloc = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
    const uint32_t pv = WinPic110CallEax1(SlotFn(alloc, 3), Bits(alloc), vt, n[0]);
    const uint32_t c1 = h2::rd<uint32_t>(Ptr(pv), 0);
    h2::wr<uint32_t>(self, 0x30, pv + 4u);
    h2::wr<uint32_t>(self, 0x34, c1);
    h2::wr<uint8_t>(self, 0x96, 1);
    const uint32_t q = pv + 4u + c1 * 40u;
    const uint32_t c2 = h2::rd<uint32_t>(Ptr(q), 0);
    h2::wr<uint32_t>(self, 0x3C, q + 4u);
    h2::wr<uint32_t>(self, 0x38, c2);
    h2::wr<uint32_t>(self, 0x40, q + 4u + c2 * 4u);
    h2::callThis<uint32_t>(0x004C46A0, self);
    h2::vcall<uint32_t>(self, 131);
    const uint32_t r = WinPic110CallEax0(SlotFn(self, 138), Bits(self), h2::rd<uint32_t>(self, 0));
    h2::wr<uint8_t>(self, 0x95, 1);
    return WinPic110CallEax0(h2::resolveCall(0x005BF900), Bits(stream), r);
}

} // namespace h2::impl
