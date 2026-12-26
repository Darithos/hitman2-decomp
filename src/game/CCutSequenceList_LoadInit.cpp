// CCutSequenceList_LoadInit -- 0x004903F0 -- CCutSequenceList::LoadInit(DBREAD&) (engine/eventsbase/cutsequence.cpp; PS2 twin, vtable/high match).
// Reads the cut-sequence list's settings from the DBREAD stream and registers its messages:
//   - five flags from the stream's "read int" method (0x005C1330, __thiscall on the stream, RET 0): the BYTE fields this+0xC2, +0xC3, +0xC4 = (v != 0),
//     the DWORD this+0xAA = "read unsigned" (0x005C1430, RET 0), then the bytes this+0xC5 and this+0x76 = (v != 0);
//   - an optional sixth flag: when the type byte of the next stream item (the byte at [stream], low 6 bits) is 3, this+0xCB = (read int != 0);
//     then when the type byte of the (re-read) next item is 2, this+0xCC = "read float" (0x005C1240 DBREAD::operator float, RET 0, result in ST0).
//     (The original tests `movsx(b) != 0xFF` before masking: always true for a sign-extended byte, so the mask is always applied.)
//   - this+0xC6 = 0; 19 messages registered with ZEngineDataBase::RegisterZMsg (0x004206E0, __thiscall on [g_pSysInterface+0x98], RET 16:
//     (name, 0, "Z:\code\engine\eventsbase\cutsequence.cpp" 0x006886C0, source line 0x10F .. 0x121)); AX goes to the WORD fields this+0x78 .. this+0x9C;
//   - n = [this+0x118] = [[this+0x6E]+0x18]->vf5() (+0x14, RET 0: receiver unknown); this+0xBA = new(n) and this+0xBE = new([this+0x118])
//     (0x004DFA10, __cdecl operator new, one argument); both byte arrays cleared for i = 0 .. [this+0x118]-1 (signed; the count and both array pointers
//     re-read every iteration as in the original);
//   - GetSceneCom (0x00422270, __thiscall on [g_pSysInterface+0x98], RET 0)->vf23(0x0068872C, [0x006AC664], 2) (+0x5C);
//   - finally [g_pSysInterface+0x1704]->vf3(0x006AC614, 0x00688714, 0) (+0xC).
//
//   uint32_t __thiscall CCutSequenceList::LoadInit(DBREAD* stream);       // RET 4
//   EAX AT THE RET: the result of the last call, slot 3 of [g_pSysInterface+0x1704] (receiver class unknown). That callee may return without writing EAX,
//   so it is entered through a naked preload thunk with the EAX the original has there (`mov eax,[ecx]`: that object's vtable pointer).
//
// Pop counts of the three virtual calls (receivers unknown; the original has no ESP-relative read after any of them): vf5 has no pushes before it and its
// result is pushed for the cdecl new, which the `add esp,8` after the second new removes together with the second push; vf23 and vf3 get 3 pushes each
// and the epilogue (pop edi / pop esi / RET 4) follows; the PS2 twin passes exactly 3 arguments to both and none to vf5.
// Globals: g_pSysInterface 0x006A8C64 (pointer, read unchecked, re-read before every use as in the original), 0x006AC664 (the message queue handle, read once).
// Verified in the function lab (tests/lab/CCutSequenceList_LoadInit.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// __stdcall(obj, a, b, c): ECX = obj, EAX = [obj] (the vtable pointer, as the original has it), call [EAX+0xC] with (a, b, c) (12 bytes popped);
// returns the callee's EAX.
__declspec(naked) uint32_t __stdcall CCutSequenceList_LoadInit_CallSlot3(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [eax + 0Ch]
        ret  16
    }
}

uint8_t CCutSequenceList_LoadInit_NextType(void* stream) {
    const uint8_t b = rd<uint8_t>(rdp(stream, 0), 0);
    return (static_cast<int32_t>(static_cast<int8_t>(b)) != 0xFF) ? static_cast<uint8_t>(b & 0x3F) : b;
}
} // namespace

uint32_t __fastcall CCutSequenceList_LoadInit(void* self, void* /*edx*/, void* stream) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    constexpr uintptr_t kReadInt = 0x005C1330;
    wr<uint8_t>(t, 0xC2, h2::callThis<uint32_t>(kReadInt, stream) != 0 ? 1 : 0);
    wr<uint8_t>(t, 0xC3, h2::callThis<uint32_t>(kReadInt, stream) != 0 ? 1 : 0);
    wr<uint8_t>(t, 0xC4, h2::callThis<uint32_t>(kReadInt, stream) != 0 ? 1 : 0);
    wr<uint32_t>(t, 0xAA, h2::callThis<uint32_t>(0x005C1430, stream));
    wr<uint8_t>(t, 0xC5, h2::callThis<uint32_t>(kReadInt, stream) != 0 ? 1 : 0);
    wr<uint8_t>(t, 0x76, h2::callThis<uint32_t>(kReadInt, stream) != 0 ? 1 : 0);
    if (CCutSequenceList_LoadInit_NextType(stream) == 3)
        wr<uint8_t>(t, 0xCB, h2::callThis<uint32_t>(kReadInt, stream) != 0 ? 1 : 0);
    if (CCutSequenceList_LoadInit_NextType(stream) == 2)
        wr<float>(t, 0xCC, h2::callThis<float>(0x005C1240, stream));
    wr<uint8_t>(t, 0xC6, 0);

    // message names, registered from source lines 0x10F .. 0x121 of "Z:\code\engine\eventsbase\cutsequence.cpp" (0x006886C0)
    static const uint32_t kMsgNames[19] = {0x0068882C, 0x00686A4C, 0x00688818, 0x00688800, 0x006886A8, 0x006887E8, 0x006874F8,
                                           0x006874EC, 0x0068559C, 0x006829EC, 0x006886A0, 0x006887D0, 0x006887B8, 0x006887A4,
                                           0x006875D8, 0x00688790, 0x00688780, 0x0068875C, 0x00688738};
    for (uint32_t i = 0; i < 19; ++i) {
        const uint32_t id = h2::callThis<uint32_t>(0x004206E0, rdp(h2::gp(0x006A8C64), 0x98), kMsgNames[i], 0u, 0x006886C0u, 0x10Fu + i);
        wr<uint16_t>(t, 0x78 + 2 * i, static_cast<uint16_t>(id));
    }

    const uint32_t n = h2::vcall<uint32_t>(rdp(rdp(t, 0x6E), 0x18), 5);
    wr<uint32_t>(t, 0x118, n);
    wr<uint32_t>(t, 0xBA, h2::callCdecl<uint32_t>(0x004DFA10, n));
    const uint32_t b = h2::callCdecl<uint32_t>(0x004DFA10, rd<uint32_t>(t, 0x118));
    int32_t count = rd<int32_t>(t, 0x118);
    wr<uint32_t>(t, 0xBE, b);
    for (int32_t i = 0; i < count; ++i) {
        wr<uint8_t>(rdp(t, 0xBA), i, 0);
        wr<uint8_t>(rdp(t, 0xBE), i, 0);
        count = rd<int32_t>(t, 0x118);
    }

    void* const com = h2::callThis<void*>(0x00422270, rdp(h2::gp(0x006A8C64), 0x98));
    h2::vcall<uint32_t>(com, 23, 0x0068872Cu, h2::g<uint32_t>(0x006AC664), 2u);
    return CCutSequenceList_LoadInit_CallSlot3(rdp(h2::gp(0x006A8C64), 0x1704), 0x006AC614u, 0x00688714u, 0u);
}

} // namespace h2::impl
