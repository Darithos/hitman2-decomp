// CClothBundle_Load -- 0x004CBCB0 -- CClothBundle::Load(ZLoadGame*) (slot 3 of the vtable 0x00652BE8 that the constructor 0x004CC6FD stores into [this]; the vtable dword at 0x00652BF4 holds it):
// clear flag bit 6, ask the object for its database reader through vtable slot 9, run LoadInit on it, then read the id (+0x74) and the string pointer (+0x7C) from the load stream; returns true.
//
//   uint32_t __thiscall CClothBundle_Load(void* this, void* loadGame);     // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last call (`mov al,1` writes only AL)
//
//   [this+8] &= 0xFFFFFFBF;                       // `and dword ptr [esi+8],0xFFFFFFBF`: one read-modify-write
//   db = this.vf9();                              // `mov eax,[esi] ; call [eax+0x24]`: slot 0x24/4 = 9 of the stored vtable 0x00652BE8 (slot target 0x00422720: `lea eax,[ecx+0x34] ; ret`,
//                                                 //  no stack argument); ECX = this, EAX = the vtable pointer at the call
//   0x004CBAF0(this, db);                         // LoadInit: __thiscall, one argument, RET 4 (its result is dead)
//   0x0042BDE0(loadGame, this+0x74);              // __thiscall on the stream (ECX = loadGame), one argument = a POINTER to the field, RET 4 (reads 4 bytes through the stream's vtable)
//   r = 0x0042BFA0(loadGame, this+0x7C);          // same, RET 4: reads the string (allocates it) and stores the pointer through the argument
//   return (r & 0xFFFFFF00) | 1;
//
// Callee-EAX (R1): the vf9 result reaches an argument of LoadInit, and a slot can be overridden by a subclass that returns without writing EAX (the original then passes the vtable pointer):
// the virtual call goes through a naked preload thunk (ECX = this, EAX = the vtable pointer) and the lab mocks slot 9 with a naked pass-through. 0x0042BFA0 writes all of EAX on every path
// (`mov eax,esi` before each `ret 4`, it returns the stream), so a plain call is enough for the last call.
// PS2 twin CClothBundle::Load: same shape (vf 0x28 = PC 0x24, offsets +0x78/+0x80 there). Convention from the asm (`mov esi,ecx`, `[esp+0xc]` after two pushes, `ret 4`).
// Verified in the function lab (tests/lab/CClothBundle_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]   (EAX = the vtable pointer at the call, no stack argument)
__declspec(naked) uint32_t __stdcall CClothBundle_Load_CallVf9(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x24]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CClothBundle_Load(void* self, void* /*edx*/, void* loadGame) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    const uint32_t db = CClothBundle_Load_CallVf9(self);
    h2::callThis<uint32_t>(0x004CBAF0, self, db);
    h2::callThis<uint32_t>(0x0042BDE0, loadGame, static_cast<void*>(p + 0x74));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BFA0, loadGame, static_cast<void*>(p + 0x7C));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
