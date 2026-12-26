// FUN_005f8e20 -- 0x005F8E20 -- soundgraph.cpp: LOAD of a sound graph from a stream (the read counterpart of its save): 0x005F8DA0(this) (reset, thiscall plain RET),
// then the node count and every node record (0xE0 bytes each, array at [this+8]) are read field by field through the stream reader function pointers held in .rdata:
//   R32  = *(fn*)0x00664448 (EBP, read once at entry; pristine 0x0042BDE0: stream->vf6(p, 4)),  R32b = *(fn*)0x006643FC (EBX, read once before the first node; pristine
//   0x0042BDE0),  *(fn*)0x006643E0 / 0x00664400 (12 bytes, pristine 0x0042BEA0) / 0x00664410 / 0x00664454 (pristine 0x0042C010: stream->vf10(x)) read at each call;
//   all are __thiscall(stream, p) RET 4.
//   R32(&this->0x80C);  for (i = 0; i < (int)this->0x80C; ++i) { e = [this+8] + 0xE0 * i;  read the fields +0, +0xC, +0x10 (12), +0x1C (12), +0x28, +0x38, +0x3C, +0x40 .. +0x54,
//     +0x58, +0x5C, +0x60, +4, +8, +0x64, +0x68, +0x6C, +0x70, +0x74, +0x78, +0x7C in the original's order and through the original's pointer for each;
//     e->0x2C / 0x30 / 0x34 = 0x005F9720(ECX = [[0x006643D8]]->0x189C + 0x852, stream) (thiscall RET 4; [0x006643D8] is the .rdata pointer to g_pSysInterface 0x006A8C64,
//     re-read for each call); e->0x80 = 0 }
//   this->0x810 = i;  h = this->0;  (*0x006643E0)(stream, h+0xC), (h+0x10), (h+0x14) (one pointer read for the three);  (*0x00664454)(stream, h->8);
//   stream->vf6(h->4, 4 * h->0x10 + 4);  return stream->vf6(this->4, 4 * h->0x10 + 4)   (slot 6 = +0x18 of the stream's vtable, two arguments, as 0x0042BDE0 calls it).
//
//   uint32_t __thiscall FUN_005f8e20(void* this, void* stream);      // RET 4; ECX = this read first
//   EAX AT THE RET: the EAX of the last stream->vf6 call. That is a virtual call through the stream (receiver class not known from this code: `receiver unknown slot 6`),
//   so both go through a naked preload thunk that enters it with the original's EAX (first call: h->4; last call: 4 * h->0x10 + 4, the value of `lea eax,[ecx*4+4]`) (callee-EAX rule).
// Globals: g_pSysInterface 0x006A8C64 read through the .rdata pointer 0x006643D8 (three times); the .rdata function-pointer dwords above are constants (read with h2::g).
// Verified in tests/lab/FUN_005f8e20.cpp (the .rdata function-pointer dwords are patched to logging mocks for the test and restored).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __fastcall(stream, eaxIn, a, b): stream->vf6(a, b) (+0x18, pops 8) entered with EAX = eaxIn; returns the slot's EAX.
__declspec(naked) uint32_t __fastcall FUN_005f8e20_Vf6Eax(void* /*stream*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [ecx]
        jmp  dword ptr [edx + 0x18]
    }
}

inline void FUN_005f8e20_rd(uintptr_t fn, void* stream, void* p) { h2::callThis<uint32_t>(fn, stream, p); }
} // namespace

uint32_t __fastcall FUN_005f8e20(void* self, void* /*edx*/, void* stream) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x005F8DA0, self);
    const uintptr_t r32 = h2::g<uint32_t>(0x00664448);           // EBP
    FUN_005f8e20_rd(r32, stream, t + 0x80C);
    int32_t i = 0;
    if (h2::rd<int32_t>(t, 0x80C) > 0) {
        const uintptr_t r32b = h2::g<uint32_t>(0x006643FC);      // EBX
        uint32_t off = 0;
        do {
            uint8_t* const e = static_cast<uint8_t*>(h2::rdp(t, 8)) + off;
            FUN_005f8e20_rd(h2::g<uint32_t>(0x006643E0), stream, e + 0x00);
            FUN_005f8e20_rd(h2::g<uint32_t>(0x006643E0), stream, e + 0x0C);
            FUN_005f8e20_rd(h2::g<uint32_t>(0x00664400), stream, e + 0x10);
            FUN_005f8e20_rd(h2::g<uint32_t>(0x00664400), stream, e + 0x1C);
            FUN_005f8e20_rd(r32, stream, e + 0x28);
            FUN_005f8e20_rd(h2::g<uint32_t>(0x006643E0), stream, e + 0x38);
            FUN_005f8e20_rd(h2::g<uint32_t>(0x006643E0), stream, e + 0x3C);
            for (uint32_t f = 0x40; f <= 0x54; f += 4) FUN_005f8e20_rd(r32b, stream, e + f);
            FUN_005f8e20_rd(r32, stream, e + 0x58);
            FUN_005f8e20_rd(r32, stream, e + 0x5C);
            FUN_005f8e20_rd(r32, stream, e + 0x60);
            FUN_005f8e20_rd(h2::g<uint32_t>(0x006643E0), stream, e + 0x04);
            FUN_005f8e20_rd(r32, stream, e + 0x08);
            FUN_005f8e20_rd(h2::g<uint32_t>(0x00664410), stream, e + 0x64);
            FUN_005f8e20_rd(r32b, stream, e + 0x68);
            FUN_005f8e20_rd(r32b, stream, e + 0x6C);
            FUN_005f8e20_rd(r32, stream, e + 0x70);
            FUN_005f8e20_rd(r32, stream, e + 0x74);
            FUN_005f8e20_rd(r32b, stream, e + 0x78);
            FUN_005f8e20_rd(r32b, stream, e + 0x7C);
            for (uint32_t f = 0x2C; f <= 0x34; f += 4) {
                void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
                uint8_t* const obj = static_cast<uint8_t*>(h2::rdp(sys, 0x189C)) + 0x852;
                h2::wr<uint32_t>(e, f, h2::callThis<uint32_t>(0x005F9720, obj, stream));
            }
            h2::wr<uint32_t>(e, 0x80, 0);
            ++i;
            off += 0xE0;
        } while (i < h2::rd<int32_t>(t, 0x80C));
    }
    uint8_t* h = static_cast<uint8_t*>(h2::rdp(t, 0));
    h2::wr<int32_t>(t, 0x810, i);
    const uintptr_t r12 = h2::g<uint32_t>(0x006643E0);           // EBX after the loop
    FUN_005f8e20_rd(r12, stream, h + 0x0C);
    FUN_005f8e20_rd(r12, stream, static_cast<uint8_t*>(h2::rdp(t, 0)) + 0x10);
    FUN_005f8e20_rd(r12, stream, static_cast<uint8_t*>(h2::rdp(t, 0)) + 0x14);
    h = static_cast<uint8_t*>(h2::rdp(t, 0));
    h2::callThis<uint32_t>(h2::g<uint32_t>(0x00664454), stream, h2::rd<uint32_t>(h, 8));
    h = static_cast<uint8_t*>(h2::rdp(t, 0));
    const uint32_t n1 = h2::rd<uint32_t>(h, 0x10);
    const uint32_t p1 = h2::rd<uint32_t>(h, 4);
    FUN_005f8e20_Vf6Eax(stream, p1, p1, n1 * 4 + 4);           // the original's EAX here is h->4 (`mov eax,[eax+4]`)
    h = static_cast<uint8_t*>(h2::rdp(t, 0));
    const uint32_t n2 = h2::rd<uint32_t>(h, 0x10);
    const uint32_t p2 = h2::rd<uint32_t>(t, 4);
    return FUN_005f8e20_Vf6Eax(stream, n2 * 4 + 4, p2, n2 * 4 + 4);
}

} // namespace h2::impl
