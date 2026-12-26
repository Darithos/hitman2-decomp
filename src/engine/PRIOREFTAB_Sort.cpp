// PRIOREFTAB_Sort -- 0x005AEB20 -- reftab.cpp: PRIOREFTAB::Sort() (PS2 twin name). Sorts the references of a priority reference table by priority:
// n = HiPrio (+0x20) - LoPrio (+0x1C) + 1; allocates a link array of EleCount (+0x14) * 8 bytes and n list heads (through the allocator object
// [[0x006643CC]] = [0x006A8C58] slot 1 (+4, 1 arg), or malloc 0x005A0D7B when it is null), clears the heads, walks the references with this->slot 19
// (+0x4C, RunInitPrevRef(&run)) / slot 23 (+0x5C, RunPrevRefPtr(&run)) pushing each one (last element dword = its priority) onto its priority list
// (links filled downwards from the end of the array); warns through the system com object [[0x006643D0]] slot 9 (+0x24, cdecl (obj, text 0x00699794))
// when the array was not filled exactly; allocates a REFTAB (0x1C bytes: vtable 0x0063B530, inlined constructor with m_lRefsPrBlk (+0x0C) & 0x7FFFFFFF
// (at least 1) and EleSize (+0x18)), copies every reference in priority order with REFTAB slot 1 (+4, Add(key)) + a copy of the EleSize - 1 dwords
// after the key, warns (text 0x0069978C) when REFTAB slot 5 (+0x14, count) differs from EleCount, clears this (slot 3, +0x0C) keeping EleCount, takes
// over the REFTAB's block list (+4 / +8; the REFTAB's +4 = 0), deletes it (slot 0, 1), and frees the two arrays (allocator slot 3 (+0x0C) or free 0x005A0D12).
//
//   uint32_t __thiscall PRIOREFTAB_Sort(void* this);   // plain RET (no stack argument)
//
// EAX AT THE RET: the EAX of the last free (allocator slot 3 or free 0x005A0D12, called through naked preload thunks that enter them with the original's
// EAX: the array pointer / the allocator's vtable for slot 3, 0x006A8C58 (the cell address loaded from 0x006643CC) / the previous free's EAX for free).
// Plain C++ (loops as loops; the inlined `rep stosd` / `rep movsd` are memset / a dword-then-byte copy); globals 0x006A8C58 (allocator object pointer,
// may be null) and 0x006A8C5C (system com object pointer), both reached through the .rdata pointers 0x006643CC / 0x006643D0.
// The operator-new-returned-0 path of the REFTAB (`mov [esp+0x14],edi` at 0x005AEC7B) leads to a call through a null object in the original: not driven.
// pad 0x005AEC9B(1 byte, executed: `nop`) and 0x005AEC9C(4 bytes, executed: `lea esp,[esp]`) are not reproduced.
// Verified in the function lab (tests/lab/PRIOREFTAB_Sort.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// obj->slot(off)(arg), thiscall with one stack argument, entered with EAX = eaxIn; returns the callee's full EAX.
__declspec(naked) uint32_t __fastcall PRIOREFTAB_Sort_PreV(void* /*ecx_in*/, uint32_t /*edx_in*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        mov  edx, dword ptr [eax + edx]
        push dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 0Ch]
        call edx
        ret  8
    }
}
// fn(arg), cdecl with one stack argument, entered with EAX = eaxIn; returns the callee's full EAX.
__declspec(naked) uint32_t __fastcall PRIOREFTAB_Sort_PreC(uintptr_t /*ecx_in*/, uint32_t /*edx_in*/, uint32_t /*arg*/) {
    __asm {
        mov  eax, edx
        push dword ptr [esp + 4]
        call ecx
        add  esp, 4
        ret  4
    }
}
uint8_t* PRIOREFTAB_Sort_Alloc(uint32_t size) {
    void* a = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (a != nullptr) return static_cast<uint8_t*>(h2::vcall<void*>(a, 1, size));
    return static_cast<uint8_t*>(h2::callCdecl<void*>(0x005A0D7B, size & 0x1FFFFFFFu));
}
void PRIOREFTAB_Sort_Warn(uint32_t text) {
    void* com = h2::gp(h2::g<uint32_t>(0x006643D0));
    void** vt = *static_cast<void***>(com);
    reinterpret_cast<uint32_t(__cdecl*)(void*, uint32_t)>(vt[9])(com, text);
}
}

uint32_t __fastcall PRIOREFTAB_Sort(void* self, void* /*edx*/) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    const uint32_t lo = h2::rd<uint32_t>(t, 0x1C);
    void* a = h2::gp(h2::g<uint32_t>(0x006643CC));
    const uint32_t n = h2::rd<uint32_t>(t, 0x20) - lo + 1;
    const uint32_t linkBytes = h2::rd<uint32_t>(t, 0x14) << 3;
    uint8_t* const links = a ? static_cast<uint8_t*>(h2::vcall<void*>(a, 1, linkBytes))
                             : static_cast<uint8_t*>(h2::callCdecl<void*>(0x005A0D7B, linkBytes & 0x1FFFFFFFu));
    uint8_t* top = links + h2::rd<uint32_t>(t, 0x14) * 8u;
    uint8_t* const heads = PRIOREFTAB_Sort_Alloc(n * 4);
    for (uint32_t k = 0; k < n; ++k) h2::wr<uint32_t>(heads, 4 * k, 0);
    uint8_t run[12];
    h2::vcall<uint32_t>(t, 19, run);
    for (uint8_t* r = static_cast<uint8_t*>(h2::vcall<void*>(t, 23, run)); r != nullptr; r = static_cast<uint8_t*>(h2::vcall<void*>(t, 23, run))) {
        const uint32_t idx = h2::rd<uint32_t>(r, h2::rd<int32_t>(t, 0x18) * 4 - 4) - h2::rd<uint32_t>(t, 0x1C);
        const uint32_t next = h2::rd<uint32_t>(heads, 4 * idx);
        top -= 8;
        h2::wr<uint32_t>(top, 0, next);
        h2::wr<uint32_t>(top, 4, (uint32_t)(uintptr_t)r);
        h2::wr<uint32_t>(heads, 4 * idx, (uint32_t)(uintptr_t)top);
    }
    if (top != links) PRIOREFTAB_Sort_Warn(0x00699794);
    uint8_t* const rt = PRIOREFTAB_Sort_Alloc(0x1C);
    if (rt != nullptr) {
        uint32_t blk = h2::rd<uint32_t>(t, 0x0C) & 0x7FFFFFFFu;
        const uint32_t es = h2::rd<uint32_t>(t, 0x18);
        h2::wr<uint32_t>(rt, 0, 0x0063B530u);
        if ((int32_t)blk < 1) blk = 1;
        h2::wr<uint32_t>(rt, 0x14, 0);
        h2::wr<uint32_t>(rt, 0x04, 0);
        h2::wr<uint32_t>(rt, 0x08, 0);
        h2::wr<uint32_t>(rt, 0x10, es * blk);
        h2::wr<uint32_t>(rt, 0x18, es);
        h2::wr<uint32_t>(rt, 0x0C, blk);
    }
    const uint32_t rowBytes = h2::rd<uint32_t>(t, 0x18) * 4 - 4;
    for (uint32_t i = 0; i != n; ++i) {
        for (uint8_t* node = static_cast<uint8_t*>(h2::rdp(heads, 4 * i)); node != nullptr; node = static_cast<uint8_t*>(h2::rdp(node, 0))) {
            uint8_t* const ref = static_cast<uint8_t*>(h2::rdp(node, 4));
            uint8_t* const dst = static_cast<uint8_t*>(h2::vcall<void*>(rt, 1, h2::rd<uint32_t>(ref, 0)));
            const uint8_t* src = static_cast<uint8_t*>(h2::rdp(node, 4)) + 4;
            for (uint32_t k = 0; k < (rowBytes >> 2); ++k) h2::wr<uint32_t>(dst, 4 * k, h2::rd<uint32_t>(src, 4 * k));
            for (uint32_t k = rowBytes & ~3u; k < (rowBytes & ~3u) + (rowBytes & 3u); ++k) h2::wr<uint8_t>(dst, k, h2::rd<uint8_t>(src, k));
        }
    }
    if (h2::rd<uint32_t>(t, 0x14) != h2::vcall<uint32_t>(rt, 5)) PRIOREFTAB_Sort_Warn(0x0069978C);
    const uint32_t cnt = h2::rd<uint32_t>(t, 0x14);
    h2::vcall<uint32_t>(t, 3);
    h2::wr<uint32_t>(t, 0x14, cnt);
    h2::wr<uint32_t>(t, 0x04, h2::rd<uint32_t>(rt, 0x04));
    h2::wr<uint32_t>(t, 0x08, h2::rd<uint32_t>(rt, 0x08));
    h2::wr<uint32_t>(rt, 0x04, 0);
    h2::vcall<uint32_t>(rt, 0, 1u);
    uint32_t eax;
    a = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (a != nullptr) eax = PRIOREFTAB_Sort_PreV(a, 0x0C, (uint32_t)(uintptr_t)links, (uint32_t)(uintptr_t)links);
    else eax = PRIOREFTAB_Sort_PreC(h2::resolveCall(0x005A0D12), h2::g<uint32_t>(0x006643CC), (uint32_t)(uintptr_t)links);
    a = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (a != nullptr) eax = PRIOREFTAB_Sort_PreV(a, 0x0C, (uint32_t)(uintptr_t)heads, h2::rd<uint32_t>(a, 0));
    else eax = PRIOREFTAB_Sort_PreC(h2::resolveCall(0x005A0D12), eax, (uint32_t)(uintptr_t)heads);
    return eax;
}

} // namespace h2::impl
