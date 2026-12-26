// FUN_005b6460 -- 0x005B6460 -- iozip.cpp (module guess; census r1225, no Ghidra function; referenced by the table at 0x0065F418 and the .rdata dword at
// 0x0065F440: a vtable slot of the iozip file class, no direct caller): copies the name string at [this+0xD] into a 0x108-byte stack buffer (strncpy-like
// cdecl 0x005A1980(buf, src, 0x104), then buf[0x104] = 0), frees the string (allocator object [[0x006643CC]] = [0x006A8C58] slot 3 when installed, else the
// CRT free 0x005A0D12), clears [this+0xD] and calls its own slot 13 (+0x34) with (buf, [this+9]).
//
//   uint32_t __thiscall FUN_005b6460(void* this);   // ECX = this (read: `mov esi,ecx`), plain RET (no stack arguments)
//
// Fields at the unaligned offsets +9 and +0xD (packed class). 0x006643CC is a .rdata constant (0x006A8C58, read through h2::g, not declared);
// 0x006A8C58 is the allocator pointer global.
// Pop counts (frame evidence): slot 3 of the allocator pops 4 (after the join `lea edx,[esp+8]` after one push is the buffer only with the pushed string
// gone; the CRT path pops it with `add esp,4`); own slot 13 pops 8 (after it pop esi / add esp,0x108 / RET).
// receiver unknown slot 3: the allocator object behind [0x006A8C58]. Slot 13 is this function's own class's slot (vtable at [this]).
// EAX (callee-EAX rule): slot 13's result; it is called through a naked preload thunk that enters it with EAX = [this] (the vtable, as the original's
// `mov eax,[esi] ; ... ; call [eax+0x34]`) and EDX = the buffer address (the original's `lea edx,[esp+8] ; push edx`), in case the slot reads EDX.
// Frame: the buffer is the original's whole `sub esp,0x108` area; bytes 0x105..0x107 are never written (slot 13 gets the buffer address; a mock that
// reads them would see uninitialised frame bytes: the test's mock reads 0x105 bytes).
// Verified in tests/lab/FUN_005b6460.cpp. Size 101 (0x005B6460..0x005B64C4). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// self->vf13(buf, y) entered with ECX = self, EAX = vt (the vtable the call goes through), EDX = buf (the original's `lea edx,[esp+8] ; push edx`)
__declspec(naked) uint32_t __fastcall FUN_005b6460_CallS13(void* /*self*/, uint32_t /*vt*/, void* /*buf*/, uint32_t /*y*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [esp + 4]
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        call dword ptr [eax + 34h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005b6460(void* self, void* /*edx*/) {
    uint8_t buf[0x108];
    h2::callCdecl<uint32_t>(0x005A1980, (void*)buf, h2::rd<uint32_t>(self, 0xD), 0x104u);
    const uint32_t g1 = h2::g<uint32_t>(0x006643CC);
    const uint32_t s = h2::rd<uint32_t>(self, 0xD);
    buf[0x104] = 0;
    void* const a = h2::gp(g1);
    if (a != nullptr) h2::vcall<uint32_t>(a, 3, s);
    else h2::callCdecl<uint32_t>(0x005A0D12, s);
    const uint32_t y = h2::rd<uint32_t>(self, 9);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    h2::wr<uint32_t>(self, 0xD, 0u);
    return FUN_005b6460_CallS13(self, vt, (void*)buf, y);
}

} // namespace h2::impl
