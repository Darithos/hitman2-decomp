// ZLNKOBJ::vf006 (load-game deserialiser) -- 0x0047C280 -- reads the object's state from a ZLoadGame stream.
//
//   uint32_t __thiscall ZLNKOBJ_vf006(ZLNKOBJ* this, ZLoadGame* stream);    // RET 4
//
// EAX AT THE RETs:
//   * 0x0043BC30(this, stream) returns with AL == 0: `ret` with EAX = that callee's result (full EAX; the real callee always writes AL=1 after loading EAX, so this path is theoretical);
//   * otherwise `mov al,1` after the last call, which is the virtual slot 144 (0x240) on this (real target for every ZLNKOBJ-derived class: 0x0047F620, which writes EAX on every path):
//     EAX = (result of vcall(this, 144) & 0xFFFFFF00) | 1. At that call the original's EAX is this's vtable pointer (`mov eax,[edi]; call [eax+0x240]`); 0x0047F620 ends
//     with the EAX of its own callees (0x00424330 / a further slot-144 call), so the call goes through a naked thunk that preloads EAX exactly like the original (VCall144Eax).
// Flow:  0x43BC30(this, s); if (AL==0) return it.   vcall(this,128);  vcall(s,6, this+0x70, 1);  this[0x58] = vcall(s,11) (the ECX for the next call, this[0x6C], is read first);
//   0x6134E0(this[0x6C], s);  ebx = this[0x1C];  cnt = (out) 0x42BDE0(s, &cnt);
//   if (cnt) { if (this[0x18]==0) { p = cdecl 0x4DFA10(0x28); this[0x18] = p ? thiscall 0x5AEDD0(p, 8, 0x1E) : 0; }
//              do { 0x42BDE0(s, &id); obj = vcall(this[0x18], 1, id); obj[0x74] = this; 0x47B760(obj, s); } while (++i != cnt); }
//   if (this[0x20]) do { vcall(s,6, ebx, 0x10); ebx[0x10] = vcall(s,11); ebx[0xC] = vcall(s,11); 0x42BDE0(s, &v);
//                        ebx[0x14] = v ? vcall(this[0x18], 13, v-1) + 4 : 0; ebx += 0x18; } while (++i != this[0x20]);     (this[0x20] re-read each time)
//   0x42BEE0(s, this+0x24); 0x42BEA0(s, this+0x48); 0x42BEE0(s, this+0x81); 0x42BEA0(s, this+0xA5);  if (this[0x54]) vcall(this[0x54], 1, s);  r = vcall(this,144).
// The out-variables of the original live in its frame (the count in the caller's argument slot, which the callee owns, so it starts as the stream pointer: `cnt` is initialised
// to `stream` here; the two others are uninitialised frame dwords). 0x42BDE0 (ZLoadGame::operator>>(int&)) writes 4 bytes through ZLoadGame::Get (slot 6).
// The MSVC 6 exception frame of the original (push -1 / handler 0x62E2EB / fs:[0]) is not reproduced. A null this[0x18] with a non-empty loop would crash the original as well.
// The results of the virtual calls whose value is stored (slot 11 of the stream, slot 1 / 13 of the list object) are used as returned (their targets were checked to write EAX on every path:
// 0x5AF100 and 0x5AEF00 for the list object 0x63B4B0; the stream class targets of slot 11 were not individually checked).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf006.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// this->vf144() with EAX = this's vtable pointer at the call, as in the original (`mov eax,[edi]; mov ecx,edi; call [eax+0x240]`).
__declspec(naked) uint32_t __fastcall VCall144Eax(void* /*self*/) {
    __asm {
        mov  eax, [ecx]
        call dword ptr [eax + 240h]
        ret
    }
}
} // namespace

uint32_t __fastcall ZLNKOBJ_vf006(void* self, void* /*edx*/, uint32_t stream) {
    const void* const s = reinterpret_cast<const void*>(static_cast<uintptr_t>(stream));
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r0 & 0xFFu) == 0u) return r0;
    const uint8_t* const b = static_cast<const uint8_t*>(self);
    h2::vcall<uint32_t>(self, 128);
    h2::vcall<uint32_t>(s, 6, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b + 0x70)), 1u);
    const uint32_t v58 = h2::vcall<uint32_t>(s, 11);
    const void* const ecx6c = h2::rdp(self, 0x6C);
    h2::wr<uint32_t>(self, 0x58, v58);
    h2::callThis<uint32_t>(0x006134E0, ecx6c, stream);
    uint8_t* ebx = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0x1C)));
    uint32_t cnt = stream;
    h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&cnt)));
    if (cnt != 0u) {
        if (h2::rd<uint32_t>(self, 0x18) == 0u) {
            const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x28u);
            uint32_t h = 0u;
            if (p != 0u) h = h2::callThis<uint32_t>(0x005AEDD0, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 8u, 0x1Eu);
            h2::wr<uint32_t>(self, 0x18, h);
        }
        uint32_t i = 0;
        if (cnt != 0u) {
            do {
                uint32_t id = 0;
                h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&id)));
                const void* const list = h2::rdp(self, 0x18);
                const uint32_t obj = h2::vcall<uint32_t>(list, 1, id);
                h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(obj)), 0x74, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
                h2::callThis<uint32_t>(0x0047B760, reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), stream);
                ++i;
            } while (i != cnt);
        }
    }
    uint32_t n2 = h2::rd<uint32_t>(self, 0x20);
    if (n2 != 0u) {
        uint32_t i = 0;
        do {
            h2::vcall<uint32_t>(s, 6, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ebx)), 0x10u);
            h2::wr<uint32_t>(ebx, 0x10, h2::vcall<uint32_t>(s, 11));
            h2::wr<uint32_t>(ebx, 0x0C, h2::vcall<uint32_t>(s, 11));
            uint32_t v = 0;
            h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&v)));
            if (v != 0u) {
                const void* const list = h2::rdp(self, 0x18);
                const uint32_t r = h2::vcall<uint32_t>(list, 13, v - 1u);
                h2::wr<uint32_t>(ebx, 0x14, r + 4u);
            } else {
                h2::wr<uint32_t>(ebx, 0x14, 0u);
            }
            n2 = h2::rd<uint32_t>(self, 0x20);
            ebx += 0x18;
            ++i;
        } while (i != n2);
    }
    h2::callThis<uint32_t>(0x0042BEE0, s, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b + 0x24)));
    h2::callThis<uint32_t>(0x0042BEA0, s, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b + 0x48)));
    h2::callThis<uint32_t>(0x0042BEE0, s, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b + 0x81)));
    h2::callThis<uint32_t>(0x0042BEA0, s, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b + 0xA5)));
    const void* const p54 = h2::rdp(self, 0x54);
    if (p54 != nullptr) h2::vcall<uint32_t>(p54, 1, stream);
    const uint32_t last = VCall144Eax(self);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
