// FUN_005f9060 -- 0x005F9060 -- serializer of the sound graph's node table (soundgraph.cpp; one direct caller 0x005EE0B4 in FUN_005ee080): writes this+0x80C, then each used node
// of the 512-node array at [this+8] (stride 0xE0, a node is used when its dword +0x0C is non-zero) field by field to `stream`, then the header fields [this]+0x0C / +0x10 / +0x14 / +0x08,
// the header's index table ([this]+0x04, ([this]+0x10)*4+4 bytes) and a local remap table (512 dwords, zeroed; entry ((node+0x0C) & [this]+0x10) = the running count of used nodes),
// both through the stream's virtual write (slot 4).
// The writers are .rdata function pointers (all __thiscall on the stream, one stack arg, RET 4): [0x00664434] (= 0x0042BDC0, loaded ONCE at entry, the original's EBP), [0x006643F4]
// (= 0x0042BDC0, loaded once into EBX before the loop), [0x006643DC] (= 0x0042BDC0, re-read at every call in the loop, loaded once into EBX after it), [0x006643F8] (= 0x0042BE80, takes a
// pointer to a 3-dword vector), [0x00664408] (= 0x0042BDC0), [0x00664458] (= 0x0042BFF0). Per node it also asks the object at [g_pSysInterface+0x189C] (receiver class unknown):
// slot 16 (+0x40, 1 arg: node+0x70), then slot 110 (+0x1B8, 1 arg) called through the vtable pointer read for slot 16 (not re-read; ECX = [g_pSysInterface+0x189C] re-read), then
// slot 111 (+0x1BC, 1 arg, float result in ST0, vtable re-read) whose float is written as its 32-bit pattern; and calls 0x005F96C0 (__thiscall on [g_pSysInterface+0x189C]+0x852,
// args (stream, value), RET 8) for node+0x2C, +0x30, +0x34. g_pSysInterface is read through the .rdata pointer 0x006643D8 (= &g_pSysInterface), re-read wherever the original re-reads it.
//
//   uint32_t __thiscall FUN_005f9060(void* this, void* stream);   // RET 4
//   EAX = the result of the last call, stream->vf4(&table, ([this]+0x10)*4+4) (a virtual call through a loaded pointer: called through the naked preload thunk FUN_005f9060_WriteEax
//   that enters it with the original's EAX = the length, per the callee-EAX rule; the first slot-4 call goes through it too, with EAX = the header's buffer pointer as in the original).
//   Stack buffer: the original reserves 0x810 bytes: 0x800 for the remap table (rep stosd of 0x200 dwords) + 4 temps; the table here is uint32_t[0x200].
// Pop counts of the virtual calls (receivers unknown): read from the original's frame: [esp+14h] right after slot 16's push is the vtable temp stored at [esp+10h] before it, [esp+10h]
// after slot 111 is the same temp (slots 16 / 110 / 111 pop 1 each); `lea ecx,[esp+24h]` after one push is the table at [esp+20h] (the first slot-4 call popped its 2), and the epilogue
// balances only when the second pops 2.
// Verified in the function lab (tests/lab/FUN_005f9060.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(stream, buf, len, eax): stream->vf4(buf, len) entered with EAX = eax (the original's EAX at that call: the header's buffer pointer at the first call, the length at the
// second); returns the callee's EAX untouched.
__declspec(naked) uint32_t __stdcall FUN_005f9060_WriteEax(void* /*stream*/, const void* /*buf*/, uint32_t /*len*/, uint32_t /*eax*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 24]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 10h]
        ret  16
    }
}
inline void* FUN_005f9060_Sys() { return h2::gp(h2::g<uint32_t>(0x006643D8)); }
} // namespace

uint32_t __fastcall FUN_005f9060(void* self, void* /*edx*/, void* stream) {
    const uint32_t wBp = h2::g<uint32_t>(0x00664434);
    h2::callThis<uint32_t>(wBp, stream, h2::rd<uint32_t>(self, 0x80C));
    const uint32_t wBx = h2::g<uint32_t>(0x006643F4);
    uint32_t table[0x200];
    std::memset(table, 0, sizeof table);
    uint32_t count = 0;
    for (int32_t off = 0; off < 0x1C000; off += 0xE0) {
        uint8_t* const node = static_cast<uint8_t*>(h2::rdp(self, 8)) + off;
        if (h2::rd<uint32_t>(node, 0x0C) == 0) continue;
        const uint32_t flags = h2::rd<uint32_t>(node, 0x3C) & 0xFFFFFFBFu;
        h2::callThis<uint32_t>(h2::g<uint32_t>(0x006643DC), stream, h2::rd<uint32_t>(node, 0x00));
        h2::callThis<uint32_t>(h2::g<uint32_t>(0x006643DC), stream, h2::rd<uint32_t>(node, 0x0C));
        h2::callThis<uint32_t>(h2::g<uint32_t>(0x006643F8), stream, node + 0x10);
        h2::callThis<uint32_t>(h2::g<uint32_t>(0x006643F8), stream, node + 0x1C);
        h2::callThis<uint32_t>(wBp, stream, h2::rd<uint32_t>(node, 0x28));
        h2::callThis<uint32_t>(h2::g<uint32_t>(0x006643DC), stream, h2::rd<uint32_t>(node, 0x38));
        h2::callThis<uint32_t>(h2::g<uint32_t>(0x006643DC), stream, flags);
        for (uint32_t f = 0x40; f <= 0x54; f += 4) h2::callThis<uint32_t>(wBx, stream, h2::rd<uint32_t>(node, f));
        for (uint32_t f = 0x58; f <= 0x60; f += 4) h2::callThis<uint32_t>(wBp, stream, h2::rd<uint32_t>(node, f));
        h2::callThis<uint32_t>(h2::g<uint32_t>(0x006643DC), stream, h2::rd<uint32_t>(node, 0x04));
        h2::callThis<uint32_t>(wBp, stream, h2::rd<uint32_t>(node, 0x08));
        h2::callThis<uint32_t>(h2::g<uint32_t>(0x00664408), stream, h2::rd<uint32_t>(FUN_005f9060_Sys(), 0x14));
        void* obj = h2::rdp(FUN_005f9060_Sys(), 0x189C);
        const void* const vt = h2::rdp(obj, 0);
        const uint32_t r16 = h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x40), obj, h2::rd<uint32_t>(node, 0x70));
        obj = h2::rdp(FUN_005f9060_Sys(), 0x189C);
        const uint32_t r110 = h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x1B8), obj, r16);   // through the vtable read for slot 16
        obj = h2::rdp(FUN_005f9060_Sys(), 0x189C);
        const float f111 = h2::vcall<float>(obj, 111, r110);
        uint32_t f111bits;
        std::memcpy(&f111bits, &f111, 4);
        h2::callThis<uint32_t>(wBx, stream, f111bits);
        h2::callThis<uint32_t>(wBx, stream, h2::rd<uint32_t>(node, 0x6C));
        h2::callThis<uint32_t>(wBp, stream, h2::rd<uint32_t>(node, 0x70));
        h2::callThis<uint32_t>(wBp, stream, h2::rd<uint32_t>(node, 0x74));
        h2::callThis<uint32_t>(wBx, stream, h2::rd<uint32_t>(node, 0x78));
        h2::callThis<uint32_t>(wBx, stream, h2::rd<uint32_t>(node, 0x7C));
        for (uint32_t f = 0x2C; f <= 0x34; f += 4) {
            const uint32_t v = h2::rd<uint32_t>(node, f);
            uint8_t* const o = static_cast<uint8_t*>(h2::rdp(FUN_005f9060_Sys(), 0x189C));
            h2::callThis<uint32_t>(0x005F96C0, o + 0x852, stream, v);
        }
        const uint32_t idx = h2::rd<uint32_t>(h2::rdp(self, 0), 0x10) & h2::rd<uint32_t>(node, 0x0C);
        table[idx] = count;
        ++count;
    }
    const uint32_t wDc = h2::g<uint32_t>(0x006643DC);
    h2::callThis<uint32_t>(wDc, stream, h2::rd<uint32_t>(h2::rdp(self, 0), 0x0C));
    h2::callThis<uint32_t>(wDc, stream, h2::rd<uint32_t>(h2::rdp(self, 0), 0x10));
    h2::callThis<uint32_t>(wDc, stream, h2::rd<uint32_t>(h2::rdp(self, 0), 0x14));
    h2::callThis<uint32_t>(h2::g<uint32_t>(0x00664458), stream, h2::rd<uint32_t>(h2::rdp(self, 0), 0x08));
    {
        const void* const hdr = h2::rdp(self, 0);
        const uint32_t n = h2::rd<uint32_t>(hdr, 0x10);
        const uint32_t p = h2::rd<uint32_t>(hdr, 0x04);
        FUN_005f9060_WriteEax(stream, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), n * 4 + 4, p);
    }
    const uint32_t n = h2::rd<uint32_t>(h2::rdp(self, 0), 0x10);
    return FUN_005f9060_WriteEax(stream, table, n * 4 + 4, n * 4 + 4);
}

} // namespace h2::impl
