// FUN_005dc740 -- 0x005DC740 -- (scriptengine.cpp by its neighbours; no Ghidra function: reached only by the tail jmp at 0x005D5436 of the verified thunk FUN_005d5430) make a new
// 0x15-byte buffer object (vtable 0x00648118, the SerialInfo_t stream class), size it from the script object [this] and hand it to that object; return the new object.
//
//   void* __thiscall FUN_005dc740(void* this);     // plain RET, no stack argument; EAX = the new object
//
//   o = operator_new(0x15);                        // 0x005D4FD0: __cdecl (`add esp,4`), one argument, picks the allocator itself (it loads ECX before reading it)
//   if (o) { o[4] = o[8] = o[0xC] = 0; (byte)o[0x14] = 0; o[0] = 0x00648118; }   // inlined constructor
//   n = 0x005E5710([this]);                        // __thiscall, no stack argument, plain RET: the size needed
//   o->vf3(n + 5);                                 // +0xC of the vtable 0x00648118 the function itself stores = 0x005DE5E0 (RET 4: one argument)
//   0x005E55F0([this], o);                         // __thiscall, RET 4 ([this] re-read after the virtual call, like the original)
//   return o;                                      // `mov eax,esi`
//
// When operator_new returns 0 the original goes on with o = 0 and faults reading the vtable through it (`xor esi,esi ; mov edx,[esi]`); the reimplementation does the same (page 0).
// EAX is written in full (`mov eax,esi`) on the only return. Slot 3 read from the vtable 0x00648118 stored at 0x005DC760 (receiver class exact: no subclass can reach the site).
// Verified in the function lab (tests/lab/FUN_005dc740.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dc740(void* self, void* /*edx*/) {
    const uint32_t o = h2::callCdecl<uint32_t>(0x005D4FD0, 0x15u);
    void* obj = nullptr;
    if (o != 0u) {
        obj = reinterpret_cast<void*>(static_cast<uintptr_t>(o));
        h2::wr<uint32_t>(obj, 4, 0u);
        h2::wr<uint32_t>(obj, 8, 0u);
        h2::wr<uint32_t>(obj, 0xC, 0u);
        h2::wr<uint8_t>(obj, 0x14, 0);
        h2::wr<uint32_t>(obj, 0, 0x00648118u);
    }
    const uint32_t n = h2::callThis<uint32_t>(0x005E5710, h2::rdp(self, 0));
    h2::vcall<uint32_t>(obj, 3, n + 5u);      // slot 3 of the vtable 0x00648118 (stored above)
    h2::callThis<uint32_t>(0x005E55F0, h2::rdp(self, 0), obj);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
}

} // namespace h2::impl
