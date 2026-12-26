// ZWINOBJ vtable slot 137 -- 0x004B9FF0 -- map a small code a1 (0..6) to a window-style constant; any other value builds (and immediately destroys) a temporary 0x80-byte string object.
//
//   uint32_t __thiscall ZWINOBJ_vf137(ZWINOBJ* this, uint32_t a1, uint32_t a2 /*unused*/);    // RET 8; EAX = the constant (always a full `mov eax,esi`)
//
//   switch (a1) {                                   // `cmp eax,6; ja default; jmp [0x004BA09C + a1*4]`: UNSIGNED compare (0xFFFFFFFF goes to the default), table read from the exe
//     case 0: r = 0x60010; break;                   // 0x004BA080 (the common tail, ESI already = 0x60010)
//     case 1: r = 0x60012; break;                   // 0x004BA021
//     case 2: r = 0x60014; break;                   // 0x004BA028
//     case 3: r = 0x60011; break;                   // 0x004BA02F
//     case 4: r = 0x60018; break;                   // 0x004BA036
//     case 5: r = 0x60210; break;                   // 0x004BA03D
//     case 6: r = 0x60211; break;                   // 0x004BA044
//     default:                                      // 0x004BA04B, r = 0x60010
//         char buf[0x80];                           // the temporary lives in a 0x80-byte stack frame region (`sub esp,0x80`, buf = the lowest 0x80 bytes): ZBuf/ZString-like object
//         res = this->slot114(buf, 1);              // `mov eax,[ecx]; push 1; lea edx,[esp+8]; push edx; call [eax+0x1C8]`: __thiscall RET 8 (0x0043C5F0 in every vtable that holds
//                                                   //  this method), the callee fills buf (up to the whole 0x80 bytes) and returns a pointer (ECX for the next call)
//         0x005B3060(res);                          // `mov ecx,eax; call`: __thiscall, no stack argument, `mov eax,[ecx]; ret` (result ignored)
//         0x005B28D0(buf);                          // `lea ecx,[esp+4]; call`: __thiscall no stack argument: the temporary's destructor (frees the heap block unless it is the inline one)
//   }
//   return r;                                       // `mov eax,esi`: a full write; no callee result reaches EAX, so no callee-EAX preload matters
//
// ARITY: slot 114 of the holder classes (ZFONT, ZWINOBJ, ZCHAROBJ, ZExtCharObj, ZLINEOBJ, ZFRAME, ZTTFONT, ZWINPIC) is 0x0043C5F0 (RET 8) in all of them (data/vtables_raw.json).
// R2: the whole 0x80-byte buffer is the callee's. NOT REPRODUCED (and not observable unless an exception propagates out of one of the three calls): the MSVC C++ exception frame of the
// original (`push -1; push 0x0063105B; fs:[0] = esp` ... `fs:[0] = old`, try-level 0 around 0x005B3060, destruction of buf by the unwind handler); the project does the same for the other
// SEH-framed functions (e.g. Z2DOBJ_create). If a hardware exception hits inside these calls, the original's frame handler would have run the temporary's destructor; this one does not.
// UNCHECKED BY THE LAB: the real slot-114 target, 0x005B3060 and 0x005B28D0 (all mocked); the unwinding behaviour above.
// Verified in the function lab (tests/lab/ZWINOBJ_vf137.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINOBJ_vf137(void* self, void* /*edx*/, uint32_t a1, uint32_t /*a2*/) {
    uint32_t r = 0x60010u;
    switch (a1) {
        case 0: break;
        case 1: r = 0x60012u; break;
        case 2: r = 0x60014u; break;
        case 3: r = 0x60011u; break;
        case 4: r = 0x60018u; break;
        case 5: r = 0x60210u; break;
        case 6: r = 0x60211u; break;
        default: {
            uint8_t buf[0x80];
            void* const res = h2::vcall<void*>(self, 114, static_cast<void*>(buf), 1u);
            h2::callThis<uint32_t>(0x005B3060, res);
            h2::callThis<uint32_t>(0x005B28D0, static_cast<void*>(buf));
            break;
        }
    }
    return r;
}

} // namespace h2::impl
