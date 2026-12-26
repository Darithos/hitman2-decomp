// FUN_00432a00 -- 0x00432A00 -- zcamera.cpp: transforms the geometry nodes of a (two-ended) node list and the root transform of a2 through `this` into the space of a1.
//   sentinel = [a2 + 0x54]; for each of the two list ends node = [sentinel + 0x1C] and [sentinel + 0x20] (skipped when node == sentinel):
//        node->vf33(mat, vec) ; this->vf38(mat, vec) ; a1->vf85([node + 8], mat, vec)
//   then  0x005BD0E0(this = a2, mat, vec)  (ZBaseGeom::GetRootTM, __thiscall RET 8) ; this->vf38(mat, vec) ; return a1->vf86(a2, mat, vec)
//   `mat` = 36 bytes and `vec` = 12 bytes of the original's 0x30-byte stack frame (vec at the frame base, mat at +0x0C), all of it passed by address to the callees.
//
//   uint32_t __thiscall FUN_00432a00(void* this, void* a1, void* a2);   // RET 8
//   EAX = whatever the last call (a1 vf86, +0x158, 3 stack args) leaves: the original enters it with EAX = [a1] (the vtable pointer) and a slot that writes only part of EAX
//   hands that back, so the call goes through a naked preload thunk (callee-EAX rule); the lab mock of slot 86 is a naked pass-through.
//   Vtable slots (call [reg+disp] / 4): node vf33 = +0x84 (2 args), this vf38 = +0x98 (2 args), a1 vf85 = +0x154 (3 args), a1 vf86 = +0x158 (3 args). Receiver classes not identified
//   (`receiver unknown slot 33 / 38 / 85 / 86`). The results of the other calls are dead. EDX at the vf86 call holds `mat` in the original (compiler leftover; nothing reads it).
// Locals: the 0x30-byte frame is the room the callees may write (R2). Verified in the function lab (tests/lab/FUN_00432a00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// thiscall obj->vf86(a2, mat, vec) entered with EAX = [obj] (the vtable pointer), as the original does.
__declspec(naked) uint32_t __stdcall FUN_00432a00_CallVf86(void* /*obj*/, void* /*a2*/, void* /*mat*/, void* /*vec*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [eax + 0x158]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00432a00(void* self, void* /*edx*/, void* a1, void* a2) {
    uint8_t frame[0x30];
    void* const vec = frame;
    void* const mat = frame + 0x0C;
    void* const sentinel = h2::rdp(a2, 0x54);
    void* node = h2::rdp(sentinel, 0x1C);
    if (node != sentinel) {
        h2::vcall<uint32_t>(node, 33, mat, vec);
        h2::vcall<uint32_t>(self, 38, mat, vec);
        h2::vcall<uint32_t>(a1, 85, h2::rd<uint32_t>(node, 8), mat, vec);
    }
    node = h2::rdp(sentinel, 0x20);
    if (node != sentinel) {
        h2::vcall<uint32_t>(node, 33, mat, vec);
        h2::vcall<uint32_t>(self, 38, mat, vec);
        h2::vcall<uint32_t>(a1, 85, h2::rd<uint32_t>(node, 8), mat, vec);
    }
    h2::callThis<uint32_t>(0x005BD0E0, a2, mat, vec);
    h2::vcall<uint32_t>(self, 38, mat, vec);
    return FUN_00432a00_CallVf86(a1, a2, mat, vec);
}

} // namespace h2::impl
