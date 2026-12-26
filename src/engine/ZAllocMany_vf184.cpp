// ZAllocMany vtable slot 184 (the same code is also slot 144 of ZParticleController, 208 of ZItemContainer, 162 of ZWINPIC, 450 of ZTRACKLNKHM2) -- 0x00447C30 --
// a message dispatcher: a switch on a message-id dword, implemented by a byte-index table + a jump table (the "computed" jump).
//
//   uint32_t __thiscall ZAllocMany_vf184(void* this, void* msg);      // RET 4; EAX = 0 on EVERY path (`xor eax,eax`)
//
//   id = msg->0x10;  index = id - 1;                                  // unsigned: id == 0 wraps to 0xFFFFFFFF
//   index > 0x3F                -> nothing                            (JA 0x447CA9)
//   byte table 0x447CD0[index] selects one of 8 jump-table targets (0x447CB0); the only indices that do anything are 0, 1, 3, 7, 15, 31, 63 (message ids 1, 2, 4, 8, 16, 32, 64):
//     id  1: this.vf26(msg + 8)                      vtable +0x68,  1 stack arg (the pointer msg+8)
//     id  2: this.vf27()                             vtable +0x6C,  no args
//     id  4: this.vf29()                             vtable +0x74,  no args      (byte-table entry 2 -> 0x447CA4)
//     id  8: this.vf10()                             vtable +0x28,  no args
//     id 16: this.vf11()                             vtable +0x2C,  no args
//     id 32: this.vf13((uint16_t)msg->0x18, msg->0x14)   vtable +0x34, 2 stack args: (word zero-extended, dword) -- the first argument is pushed LAST
//     id 64: this.vf12(arg)                          vtable +0x30,  1 stack arg whose value is the WHOLE EAX the original has at the push: `mov esi,[eax+0x14]; ... test esi,esi;
//                                                    setnz al; push eax` with EAX still holding the msg pointer, i.e. (msg & 0xFFFFFF00) | (msg->0x14 != 0)
//     every other id (3, 5, 6, 7, 9..15, 17..31, 33..63, >64, 0) -> nothing (indices that map to jump-table entry 7 = 0x447CA9)
//   return 0;
// ESI is pushed at entry and popped at every exit (it is used as scratch in the id 32/64 cases); the reimplementation is ordinary C++, which preserves ESI/EDI/EBX.
//
// Callee-EAX: every path ends in `xor eax,eax` after the call, so no callee EAX reaches the caller (no preload needed). The virtual calls are made through `this`, so the
// receivers are the five classes that hold this function; their slot targets (data/vtables_raw.json) are the same except slot 10 (ZAllocMany: 0x45FE70, others 0x43B930)
// and slot 29 (ZWINPIC: 0x4BA160, others 0x43D180).
//
// Not checkable by the lab (documented assumptions): several of the real slot targets pop a different number of stack bytes than this function pushes (e.g. slot 26 -> 0x43C7D0
// is RET 0x10 but one argument is pushed; slot 27 -> 0x43BC90 is RET 4 but none is pushed; slot 10 -> 0x43B930 RET 4 with none pushed), so those message ids cannot be
// delivered to such receivers without a stack imbalance in the original game either: this function copies the original's pushes exactly, whatever the receiver does with them.
// The lab mocks pop exactly what is pushed. The registers other than EAX/ECX at the calls (EDX = vtable pointer in the original) are not reproduced.
// Verified in the function lab (tests/lab/ZAllocMany_vf184.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf184(void* self, void* /*edx*/, void* msg) {
    const uint32_t index = h2::rd<uint32_t>(msg, 0x10) - 1u;
    if (index > 0x3Fu) return 0u;
    switch (index) {
        case 0:                                                           // id 1
            h2::vcall<uint32_t>(self, 26, static_cast<const uint8_t*>(msg) + 8);
            break;
        case 1:                                                           // id 2
            h2::vcall<uint32_t>(self, 27);
            break;
        case 3:                                                           // id 4
            h2::vcall<uint32_t>(self, 29);
            break;
        case 7:                                                           // id 8
            h2::vcall<uint32_t>(self, 10);
            break;
        case 15:                                                          // id 16
            h2::vcall<uint32_t>(self, 11);
            break;
        case 31: {                                                        // id 32
            const uint32_t p = h2::rd<uint32_t>(msg, 0x14);
            const uint32_t w = h2::rd<uint16_t>(msg, 0x18);
            h2::vcall<uint32_t>(self, 13, w, p);
            break;
        }
        case 63: {                                                        // id 64
            const uint32_t p = h2::rd<uint32_t>(msg, 0x14);
            const uint32_t arg = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(msg)) & 0xFFFFFF00u) | (p != 0 ? 1u : 0u);
            h2::vcall<uint32_t>(self, 12, arg);
            break;
        }
        default:
            break;
    }
    return 0u;
}

} // namespace h2::impl
