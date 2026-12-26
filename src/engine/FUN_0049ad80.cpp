// FUN_0049ad80 -- 0x0049AD80 -- helper of FUN_0049abe0 (eventsbase.cpp; its only caller `mov ecx,esi ; call`): walk the object list [g_pSysInterface+0x170C] through its virtual 33 (index -> id,
// 0 = end) and give every referenced engine object the same "flag 0x10" state: the INVERSE of the first object's flag 0x10.
//
//   uint32_t __thiscall FUN_0049ad80(void* /*this, ECX never read*/);   // plain RET, no stack argument; EAX = 0 at the ret (the loop ends when the virtual returns 0)
//
//   list = [sys+0x170C];  id = list.vf33(0);                      // call [vt+0x84], one stack argument (the index); EAX at the call = sys
//   bl = 1;
//   for (i = 0; id != 0; ) {
//       obj = 0x00424330([sys+0x98], id);                         // GeomRefToPtr: __thiscall, RET 4, writes all of EAX
//       if (i == 0) bl = !(byte[obj+0x44] & 0x10);                // obj is dereferenced unchecked on the first round
//       if (obj) [obj+0x44] = bl ? [obj+0x44] | 0x10 : [obj+0x44] & ~0x10;
//       list = [sys+0x170C] (re-read);  ++i;  id = list.vf33(i);  // EAX at the call = obj (the 0x00424330 result)
//   }
//   return 0;
//
// Callee-EAX rule: vf33's result is tested and then passed to 0x00424330, so BOTH vf33 calls go through a naked preload thunk (EAX = sys at the first call, obj at the next ones). g_pSysInterface
// (0x006A8C64) is re-read at every use exactly like the original (three reads per round). Receiver of vf33 = a loaded pointer (vtable of the object [sys+0x170C]): `receiver unknown slot 33`
// (0x84 / 4, read from that object's own vtable at the call).
// pad 0x0049AD9E(2 bytes `mov edi,edi`): executed in the original at the loop head, not reproduced.
// Verified in the function lab (tests/lab/FUN_0049ad80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,list ; mov edx,[ecx] ; mov eax,eaxIn ; push idx ; call [edx+0x84]
__declspec(naked) uint32_t __stdcall F9AD80_Call33(void* /*list*/, uint32_t /*idx*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x84]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0049ad80(void* /*self*/, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* list = h2::rdp(sys, 0x170C);
    uint32_t id = F9AD80_Call33(list, 0u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)));
    uint32_t bl = 1u;
    uint32_t i = 0u;
    while (id != 0u) {
        void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const obj = h2::callThis<void*>(0x00424330, engine, id);
        if (i == 0u) {
            bl = (h2::rd<uint8_t>(obj, 0x44) & 0x10u) != 0u ? 0u : 1u;
        }
        if (obj != nullptr) {
            uint32_t f = h2::rd<uint32_t>(obj, 0x44);
            f = (bl != 0u) ? (f | 0x10u) : (f & 0xFFFFFFEFu);
            h2::wr<uint32_t>(obj, 0x44, f);
        }
        list = h2::rdp(h2::gp(0x006A8C64), 0x170C);
        ++i;
        id = F9AD80_Call33(list, i, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
    }
    return 0u;
}

} // namespace h2::impl
