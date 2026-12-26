// LINKSORTREFTAB_Clear -- 0x005AF8A0 -- reftab.cpp: empty a linked reference table: delete the owned sub-object, then hand every node of the list to the table's own release method.
//
//   uint32_t __thiscall LINKSORTREFTAB_Clear(void* this);   // plain RET, no stack argument; EAX = see below (vtable of `this` read from the object, not assumed)
//
//   obj = [this+0x24];  [this+0x28] = 0;
//   if (obj) obj->vf0(1);                    // scalar deleting destructor: `mov eax,[ecx] ; push 1 ; call [eax]` (EAX = vtable of obj at the call; callee pops 1 argument)
//   node = [this+4];  [this+0x24] = [this+0x1C] = [this+0x20] = 0;
//   while (node) { next = [node+4]; this->vf25(node); node = next; }    // `call [edx+0x64]`, slot 25 of the vtable stored at [this] (EAX = node at the call; 1 argument)
//   [this+0x14] = [this+4] = 0;
//
// EAX at the RET (the original never writes it except through the callees): the last callee's result, or the CALLER's EAX when no call ran (this has no obj and an empty list): the
// second parameter is `uint32_t entryEax`. Both virtual calls go through naked preload thunks (callee-EAX rule: a callee that leaves EAX untouched returns the vtable pointer
// resp. the node pointer). The slot numbers are read from the vtable stored in the object itself (0 and 0x64/4 = 25): this class constructs with vtable 0x0065F098
// (LINKSORTREFTAB_LINKSORTREFTAB 0x005AF5A0 stores it; slot = (address read - stored vtable) / 4), the destructor slot being slot 0 of obj's own vtable.
// Verified in the function lab (tests/lab/LINKSORTREFTAB_Clear.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// fn(ecx = ecxv, eax = eaxv, one stack argument popped by the callee); EDX = fn, EBX/ESI/EDI preserved by the callee.
__declspec(naked) uint32_t __stdcall LSR_Clear_Call1(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall LINKSORTREFTAB_Clear(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* const obj = h2::rdp(self, 0x24);
    h2::wr<uint32_t>(self, 0x28, 0u);
    if (obj) {
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);
        eax = LSR_Clear_Call1(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), vt, 1u);
    }
    void* node = h2::rdp(self, 0x04);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x20, 0u);
    while (node) {
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        void* const next = h2::rdp(node, 0x04);
        const uint32_t n = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
        eax = LSR_Clear_Call1(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x64), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), n, n);
        node = next;
    }
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    return eax;
}

} // namespace h2::impl
