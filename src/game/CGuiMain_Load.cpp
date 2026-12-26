// CGuiMain_Load -- 0x0053C3B0 -- guimain.cpp: load method of the main GUI object (reads its state back from a save stream): clears flag 0x40 of this+0x8, reads a run of
// dwords / references from the stream into this, converts two geometry references (this+0x158 -> this+0x150, this+0xC10 -> this+0xC1C) through
// GeomRefToPtr 0x00424330 on the engine object [g_pSysInterface+0x98], reads 3 raw bytes through the stream's slot 6, then lets the sub-object at
// this+0xCDA load itself (its slot 1).
//
//   uint32_t __thiscall CGuiMain_Load(void* this, ZStream* s);   // RET 4
//
//   callees (all __thiscall on s, RET 4): 0x0042BDE0 (read dword into *p), 0x0042C010, 0x0042BF60, 0x0042C0E0 (read into *p);
//   0x00424330 GeomRefToPtr (__thiscall on the engine object, RET 4 via its tail jmp to 0x00428470); stream slot 6 (+0x18, two arguments: buffer, count).
// EAX: `mov al,1` after the virtual call [[this+0xCDA]+4](this+0xCDA, s): (r & ~0xFF) | 1. Callee-EAX: that receiver's class is not known here, so the call
// goes through a naked preload thunk that enters it with the original's EAX (the result of the last 0x0042BDE0 call of the loop).
// The slot-1 receiver (embedded object at this+0xCDA) is not identified: `receiver unknown slot 1`; it must pop its one argument (RET 4) for the original's
// epilogue to balance.
// Verified in the function lab (tests/lab/CGuiMain_Load.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; push s ; mov edx,[ecx] ; call [edx+4]
__declspec(naked) uint32_t __stdcall CGuiMainLoad_CallSlot1(void* /*obj*/, uint32_t /*eaxIn*/, void* /*s*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        mov  edx, [ecx]
        call dword ptr [edx + 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CGuiMain_Load(void* self, void* /*edx*/, void* s) {
    uint8_t* const p = (uint8_t*)self;
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x72);
    h2::callThis<uint32_t>(0x0042C010, s, p + 0x7A);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x12A);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x12E);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x132);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x136);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x158);
    {
        const uint32_t ref = h2::rd<uint32_t>(self, 0x158);
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        h2::wr<uint32_t>(self, 0x150, h2::callThis<uint32_t>(0x00424330, eng, ref));
    }
    for (uint32_t off = 0x15C; off <= 0x168; off += 4) h2::callThis<uint32_t>(0x0042BDE0, s, p + off);
    h2::wr<uint32_t>(self, 0x16C, 0u);
    for (uint32_t off = 0xBF0; off <= 0xC14; off += 4) h2::callThis<uint32_t>(0x0042BDE0, s, p + off);
    {
        const uint32_t ref = h2::rd<uint32_t>(self, 0xC10);
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        h2::wr<uint32_t>(self, 0xC1C, h2::callThis<uint32_t>(0x00424330, eng, ref));
    }
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0xC2C);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0xCD2);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0xCD6);
    h2::vcall<uint32_t>(s, 6, p + 0xD69, 3u);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0xD6C);
    h2::callThis<uint32_t>(0x0042BF60, s, p + 0xD70);
    h2::callThis<uint32_t>(0x0042C0E0, s, p + 0x154);
    uint32_t last = 0;
    for (int k = 0; k < 4; ++k) last = h2::callThis<uint32_t>(0x0042BDE0, s, p + 0xDB0 + 4 * k);
    const uint32_t r = CGuiMainLoad_CallSlot1(p + 0xCDA, last, s);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
