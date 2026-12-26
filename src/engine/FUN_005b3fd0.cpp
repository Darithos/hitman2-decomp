// FUN_005b3fd0 -- 0x005B3FD0 -- iozip.cpp: drain a container of nodes: for every node at the container's head, drain and release the node's object's pending items, destroy the object, and remove
// the node from the container; at the end clear two flag bytes of this.
//
//   uint32_t __thiscall FUN_005b3fd0(void* this);       // plain RET, no stack argument; EAX = the container pointer this[0] as last read (the loop top's `mov eax,[ebp]`)
//
//   for (;;) {
//       cont = this[0];  head = cont[4];
//       if (head == cont[8] || head == 0) break;                      // `cmp edi,[eax+8]` then `cmp edi,ebx`
//       obj = head[0x11];                                              // unaligned dword
//       if (obj != 0) {
//           if (this[4] == 0) {                                        // byte flag
//               char buf[12];  obj->vf18(buf);                         // `call [vtable+0x48]`, one stack argument (a 12-byte local buffer: the original reserves `sub esp,0xC`)
//               for (r = obj->vf21(buf); r != 0; r = obj->vf21(buf))   // `call [vtable+0x54]`, one stack argument, returns a pointer to a record or 0
//                   operator_delete(*r);                               // allocator = [[0x006643CC]] re-read each time; non-null: alloc->vf3(p) (`call [vtable+0xC]`, one argument); null: CRT free 0x005A0D12 (cdecl)
//           }
//           obj->vf0(1);                                               // scalar deleting destructor, `push 1 ; call [vtable]`
//       }
//       cont = this[0];  cont->vf1(head);                              // `call [vtable+4]`, one stack argument: remove the node
//   }
//   this[4] = 0;  this[5] = 0;                                         // byte stores
//
// Convention from the asm: ECX read first (`mov ebp,ecx`), no stack argument, plain `ret`. EAX at the ret is the last `mov eax,[ebp]` (the container pointer): returned in full. Every virtual
// call is `push arg ; call [slot]` followed by the next statement without a rebalance, so each receiver pops exactly its one argument; the receivers are unknown classes (`receiver unknown
// slot 0 / 1 / 3 / 18 / 21`), rule (m) is not applied. The 5 bytes of loop filler (`nop ; lea esp,[esp]` at 0x005B3FDB / 0x005B3FDC) are not reproduced: pad 005B3FDB(1 byte, skipped) /
// 005B3FDC(4 bytes, skipped). Globals: 0x006A8C58 read (pointer fixture in the test). Verified in the function lab (tests/lab/FUN_005b3fd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* FUN_005b3fd0_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall FUN_005b3fd0(void* self, void* /*edx*/) {
    uint32_t buf[3];                                           // the original's 12-byte local at [esp+0x10]
    uint32_t cont;
    for (;;) {
        cont = h2::rd<uint32_t>(self, 0);
        const uint32_t head = h2::rd<uint32_t>(FUN_005b3fd0_P(cont), 4);
        if (head == h2::rd<uint32_t>(FUN_005b3fd0_P(cont), 8)) break;
        if (head == 0u) break;
        const uint8_t flag = h2::rd<uint8_t>(self, 4);
        void* const obj = FUN_005b3fd0_P(h2::rd<uint32_t>(FUN_005b3fd0_P(head), 0x11));
        if (obj != nullptr) {
            if (flag == 0) {
                h2::vcall<uint32_t>(obj, 18, static_cast<void*>(buf));
                uint32_t r = h2::vcall<uint32_t>(obj, 21, static_cast<void*>(buf));
                while (r != 0u) {
                    const uint32_t v = h2::rd<uint32_t>(FUN_005b3fd0_P(r), 0);
                    void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
                    if (a != nullptr) h2::vcall<uint32_t>(a, 3, v);
                    else h2::callCdecl<uint32_t>(0x005A0D12, v);
                    r = h2::vcall<uint32_t>(obj, 21, static_cast<void*>(buf));
                }
            }
            h2::vcall<uint32_t>(obj, 0, 1u);
        }
        h2::vcall<uint32_t>(FUN_005b3fd0_P(h2::rd<uint32_t>(self, 0)), 1, head);
    }
    h2::wr<uint8_t>(self, 4, 0);
    h2::wr<uint8_t>(self, 5, 0);
    return cont;
}

} // namespace h2::impl
