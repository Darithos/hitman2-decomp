// FUN_00596be0 -- 0x00596BE0 -- constructor-shaped initialiser of a vehicle class: construct the embedded sub-object at +0x28, store the class vtable 0x0065E670, clear two dwords, apply the
// 0x00596CA0 preset to the sub-object, return this. Direct caller: FUN_00593680 at 0x005936F5 (`call`, convention __thiscall confirmed there).
//
//   void* __thiscall FUN_00596be0(void* this);          // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005968C0(this + 0x28);          // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead (EAX is rewritten by the `xor eax,eax` below)
//   [this] = 0x0065E670;  [this+0x10] = 0;  [this+0x14] = 0;       // vtable store, then two dword zero stores (both from the same `xor eax,eax`)
//   0x00596CA0(this);                 // __thiscall, no stack argument, plain RET: the tail thunk `add ecx,0x28 ; jmp 0x00596A20`; its result is dead (`mov eax,esi` follows)
//   return this;
//
// Calls are ordered: the sub-object constructor runs BEFORE the stores, the preset thunk AFTER them (the mocks log every call; the post-state compares the stores).
// Verified in the function lab (tests/lab/FUN_00596be0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00596be0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005968C0, static_cast<uint8_t*>(self) + 0x28);
    h2::wr<uint32_t>(self, 0, 0x0065E670u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::callThis<uint32_t>(0x00596CA0, self);
    return self;
}

} // namespace h2::impl
