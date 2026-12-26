// ZWINOBJ vtable slot 135 -- 0x004B9AC0 -- load three allocator-backed arrays from a stream: 40-byte records, 8-byte (id, pointer) pairs and 4-byte entries; then notify (vf131).
//
//   uint32_t __thiscall ZWINOBJ_vf135(ZWINOBJ* this, ZStream* stream);       // RET 4; EAX = the result of the LAST call (this.vf131()), see below
//
// 0x0042BDE0(stream, &this->0x34);                                            // __thiscall, 1 stack arg (RET 4): stream.vf6(&dst, 4); result dead
// cnt = this->0x34;
// if (cnt != 0) {
//     alloc = [[[0x006A8C64] + 0x18A0] + 0x18];                               // g_pSysInterface (global POINTER, used unchecked); re-read three times (before 0x614AB0, 0x614AF0, 0x614AD0)
//     r1 = 0x00614AB0(alloc /*ECX*/, cnt);                                    // __thiscall, 1 stack arg (RET 4; tail jmp to 0x00614A60): the allocation of cnt*40 bytes
//     this->0x30 = r1;   stream.vf6(r1, this->0x34 * 40);                     // vtable +0x18, 2 stack args (RET 8); this->0x34 is RE-READ; EAX AT THE CALL = r1
//     0x0042BDE0(stream, &this->0x38);
//     r2 = 0x00614AF0(alloc2, this->0x38);  this->0x40 = r2;                  // 8 bytes per entry
//     if (this->0x38 != 0) {
//         i = 0;  do {
//             stream.vf6(this->0x40 + i * 8, 8);                              // this->0x40 is read before and after the call
//             rec = *(uint32_t*)(this->0x40 + i * 8 + 4);
//             *(uint32_t*)(this->0x40 + i * 8 + 4) = this->0x30 + rec * 40;    // relocate the index into a pointer
//         } while (++i < this->0x38);                                         // this->0x38 is re-read every iteration (after the call)
//     }
//     r3 = 0x00614AD0(alloc3, this->0x38);  this->0x3C = r3;                  // 4 bytes per entry
//     eax = stream.vf6(r3, this->0x38 * 4);                                   // EAX AT THE CALL = r3
// } else { this->0x30 = 0; this->0x40 = 0; this->0x3C = 0; eax = 0; }         // EAX = cnt = 0 on this path
// this->0x96 = 0;
// return this.vf131();                                                        // vtable +0x20C, no args; EAX AT THE CALL = `eax` above
//
// Globals: 0x006A8C64 (read, pointer, three times).
// EAX AT THE RET / callee-EAX: the result of the vf131 call. That method (slot 131 of this's hierarchy) can return without writing EAX, then EAX is what the original had at the call: 0 on the
// empty path, and on the other path the result of the LAST stream.vf6 call (the stream is a pointer parameter: any class; a slot-6 method may itself return without writing EAX, then it is r3).
// Both calls go through naked thunks that preload ECX/EAX like the original; the lab mocks sometimes return their entry EAX. The results of the allocator calls (0x00614Axx, writing the
// full EAX: `lea`/`xor` then a tail jump to 0x00614A60) and of the other vf6 calls are dead or stored.
// Verified in the function lab (tests/lab/ZWINOBJ_vf135.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a2 ; push a1 ; call fn   -- __thiscall virtual method with TWO stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall WinObj135CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall WinObj135CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uintptr_t SlotFn(const void* obj, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(h2::rdp(obj, 0), slot * 4)); }
inline void* Allocator() { return h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18); }     // [[[0x006A8C64] + 0x18A0] + 0x18]
} // namespace

uint32_t __fastcall ZWINOBJ_vf135(void* self, void* /*edx*/, void* stream) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BDE0, stream, me + 0x34);
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x34);
    uint32_t eax;
    if (cnt != 0) {
        const uint32_t r1 = h2::callThis<uint32_t>(0x00614AB0, Allocator(), cnt);
        const uint32_t bytes1 = h2::rd<uint32_t>(self, 0x34) * 40u;
        h2::wr<uint32_t>(self, 0x30, r1);
        h2::vcall<uint32_t>(stream, 6, r1, bytes1);
        h2::callThis<uint32_t>(0x0042BDE0, stream, me + 0x38);
        void* const alloc2 = Allocator();
        const uint32_t n2 = h2::rd<uint32_t>(self, 0x38);
        const uint32_t r2 = h2::callThis<uint32_t>(0x00614AF0, alloc2, n2);
        h2::wr<uint32_t>(self, 0x40, r2);
        if (h2::rd<uint32_t>(self, 0x38) != 0) {
            uint32_t i = 0;
            uint32_t n;
            do {
                h2::vcall<uint32_t>(stream, 6, h2::rd<uint32_t>(self, 0x40) + i * 8u, 8u);
                const uint32_t base = h2::rd<uint32_t>(self, 0x40);
                void* const entries = reinterpret_cast<void*>(static_cast<uintptr_t>(base));
                const uint32_t rec = h2::rd<uint32_t>(entries, i * 8u + 4u);
                const uint32_t base30 = h2::rd<uint32_t>(self, 0x30);
                h2::wr<uint32_t>(entries, i * 8u + 4u, base30 + rec * 40u);
                n = h2::rd<uint32_t>(self, 0x38);
                ++i;
            } while (i < n);
        }
        void* const alloc3 = Allocator();
        const uint32_t n3 = h2::rd<uint32_t>(self, 0x38);
        const uint32_t r3 = h2::callThis<uint32_t>(0x00614AD0, alloc3, n3);
        const uint32_t bytes3 = h2::rd<uint32_t>(self, 0x38) * 4u;
        h2::wr<uint32_t>(self, 0x3C, r3);
        eax = WinObj135CallEax2(SlotFn(stream, 6), Bits(stream), r3, r3, bytes3);
    } else {
        h2::wr<uint32_t>(self, 0x30, 0u);
        h2::wr<uint32_t>(self, 0x40, 0u);
        h2::wr<uint32_t>(self, 0x3C, 0u);
        eax = cnt;
    }
    h2::wr<uint8_t>(self, 0x96, 0);
    return WinObj135CallEax0(SlotFn(self, 131), Bits(self), eax);
}

} // namespace h2::impl
