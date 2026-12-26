// ZInputActions_Update -- 0x00408D60 -- actions.cpp: ZInputActions::Update(): per-frame update of the input action table.
//   1. for every action in the "active" list (count this+0x1220, pointers at this+0x1224): flags byte +0x42: bit 5 (0x20) = old bit 4 (0x10), bits 5..6 cleared first
//      (`(b & 0x9F) ^ ((b & 0x10) << 1)`); the list is emptied (this+0x1220 = 0).
//   2. ReadKeyMap 0x00408390(this), ReadMouse 0x00408470(this), ReadGameController 0x00408810(this, n, list_n) for n = 0..3 with the lists 0x006812B8 / 0x006813E8 /
//      0x00681518 / 0x00681648 (addresses only), 0x00408A60(this).
//   3. for every input i < this+0x1218 (10-byte records at [this+4]: +4 binding list, +8 pressed flag, +9 raw value; raw byte = [this+0x1324][i]):
//      when the pressed flag changes: store it and the raw byte, walk the binding list (node: +0 base, +4 byte "press direction", +5 next): a base of type 0 is a simple
//      action A = base+4: A+0x41 = raw, A+0x15 += (node+4 == pressed) ? 1 : -1, A appended to the active list unless already in it; a base of type 2 (sequence) gets
//      0x0040AC90(base+4, i, pressed) (UpdateSequence, thiscall RET 8, reads the 2nd argument as a byte). Then, when the record's raw byte differs from the raw byte,
//      every type-0 action of the binding list gets A+0x41 = raw.
//   4. for every active action A: A+0x29 == A+0x15 ? (bit 0x20 of A+0x42 clear: React 0x004094D0(A)) : (bit 0x20 set: UnReact 0x00409510(A)) (both RET 4, ECX = this).
//   5. tail `jmp 0x00408320` (HandleDebugOptions, ECX = this, no stack argument, plain RET).
//
//   uint32_t __thiscall ZInputActions_Update(ZInputActions* this);      // plain RET (no stack argument), ECX = this read first
//   EAX AT THE RET: 0x00408320's EAX. HandleDebugOptions returns through `fnstsw ax ; ... ; ret` (only AX written) or tail-jumps into a vtable slot, so the upper bits can be
//   the EAX it was entered with: the last value read from this+0x1220. The tail call goes through a naked preload thunk that enters it with that EAX (callee-EAX rule).
//   tail jmp 0x00408320 as call: target takes no stack args (RET); it is entered by a jmp from the thunk, so it returns straight into this function's frame.
//
// Notes: the second argument of 0x0040AC90 is a dword whose upper 24 bits are junk in the original ([this+4]'s upper bits after `setnz dl`, or uninitialised stack bytes
// of the original's frame); the callee reads only `byte [esp+0x18]`, so this version passes the zero-extended byte. Alignment filler inside the size:
// pad 00408D7D(3 bytes, skipped) 00408E0C(4 bytes, skipped) 00408E4D(3 bytes, skipped) 00408E7F(1 byte, skipped) 00408EDD(3 bytes, skipped) (executed once per loop entry
// in the original; not reproduced). Verified in tests/lab/ZInputActions_Update.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ZInputActions_Update_tgt;
// __fastcall(self, eaxIn): enter the (resolved) 0x00408320 with ECX = self and EAX = eaxIn; it returns to our caller with its own EAX.
__declspec(naked) uint32_t __fastcall ZInputActions_Update_TailEax(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, edx
        jmp  dword ptr [ZInputActions_Update_tgt]
    }
}
} // namespace

uint32_t __fastcall ZInputActions_Update(void* self, void* /*edx*/) {
    uint8_t* const t = static_cast<uint8_t*>(self);

    // 1. shift bit 4 into bit 5 of every active action's flags, then empty the list
    if (h2::rd<uint32_t>(t, 0x1220) != 0) {
        uint32_t i = 0;
        uint8_t* slot = t + 0x1224;
        do {
            uint8_t* const a = static_cast<uint8_t*>(h2::rdp(slot, 0));
            const uint8_t b = h2::rd<uint8_t>(a, 0x42);
            h2::wr<uint8_t>(a, 0x42, static_cast<uint8_t>(((b & 0x10) << 1) ^ (b & 0x9F)));
            ++i;
            slot += 4;
        } while (i != h2::rd<uint32_t>(t, 0x1220));
    }
    h2::wr<uint32_t>(t, 0x1220, 0);

    // 2. read the devices
    h2::callThis<uint32_t>(0x00408390, self);
    h2::callThis<uint32_t>(0x00408470, self);
    h2::callThis<uint32_t>(0x00408810, self, 0u, 0x006812B8u);
    h2::callThis<uint32_t>(0x00408810, self, 1u, 0x006813E8u);
    h2::callThis<uint32_t>(0x00408810, self, 2u, 0x00681518u);
    h2::callThis<uint32_t>(0x00408810, self, 3u, 0x00681648u);
    h2::callThis<uint32_t>(0x00408A60, self);

    // 3. inputs
    if (h2::rd<uint32_t>(t, 0x1218) != 0) {
        uint32_t idx = 0;
        uint32_t off = 0;   // 10 * idx
        do {
            const uint8_t raw = h2::rd<uint8_t>(h2::rdp(t, 0x1324), idx);
            const uint8_t pressed = raw != 0 ? 1 : 0;
            uint8_t* const rec = static_cast<uint8_t*>(h2::rdp(t, 4)) + off;
            if (h2::rd<uint8_t>(rec, 8) != pressed) {
                h2::wr<uint8_t>(rec, 8, pressed);
                h2::wr<uint8_t>(static_cast<uint8_t*>(h2::rdp(t, 4)) + off, 9, raw);
                uint8_t* node = static_cast<uint8_t*>(h2::rdp(static_cast<uint8_t*>(h2::rdp(t, 4)) + off, 4));
                while (node) {
                    uint8_t* const base = static_cast<uint8_t*>(h2::rdp(node, 0));
                    if (h2::rd<uint32_t>(base, 0) == 0) {
                        uint8_t* const a = static_cast<uint8_t*>(h2::rdp(base, 4));
                        h2::wr<uint8_t>(a, 0x41, raw);
                        const uint32_t cnt0 = h2::rd<uint32_t>(a, 0x15);
                        h2::wr<uint32_t>(a, 0x15, h2::rd<uint8_t>(node, 4) == pressed ? cnt0 + 1 : cnt0 - 1);
                        const uint32_t count = h2::rd<uint32_t>(t, 0x1220);
                        uint32_t j = 0;
                        if (count != 0) {
                            const uint8_t* p = t + 0x1224;
                            while (h2::rdp(p, 0) != a) {
                                ++j;
                                p += 4;
                                if (j == count) break;
                            }
                        }
                        if (j == count) {
                            h2::wr<uint32_t>(t, 0x1224 + 4 * count, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)));
                            h2::wr<uint32_t>(t, 0x1220, h2::rd<uint32_t>(t, 0x1220) + 1);
                        }
                    }
                    if (h2::rd<uint32_t>(base, 0) == 2)
                        h2::callThis<uint32_t>(0x0040AC90, h2::rdp(base, 4), idx, static_cast<uint32_t>(pressed));
                    node = static_cast<uint8_t*>(h2::rdp(node, 5));
                }
            }
            uint8_t* const e = static_cast<uint8_t*>(h2::rdp(t, 4)) + off;
            if (h2::rd<uint8_t>(e, 9) != raw) {
                for (uint8_t* n2 = static_cast<uint8_t*>(h2::rdp(e, 4)); n2; n2 = static_cast<uint8_t*>(h2::rdp(n2, 5))) {
                    uint8_t* const base = static_cast<uint8_t*>(h2::rdp(n2, 0));
                    if (h2::rd<uint32_t>(base, 0) == 0)
                        h2::wr<uint8_t>(h2::rdp(base, 4), 0x41, raw);
                }
            }
            ++idx;
            off += 10;
        } while (idx != h2::rd<uint32_t>(t, 0x1218));
    }

    // 4. react / unreact
    uint32_t count = h2::rd<uint32_t>(t, 0x1220);
    if (count != 0) {
        uint32_t i = 0;
        const uint8_t* slot = t + 0x1224;
        do {
            uint8_t* const a = static_cast<uint8_t*>(h2::rdp(slot, 0));
            const uint32_t target = h2::rd<uint32_t>(a, 0x29);
            const uint32_t cur = h2::rd<uint32_t>(a, 0x15);
            const uint8_t fl = h2::rd<uint8_t>(a, 0x42);
            if (target == cur) {
                if ((fl & 0x20) == 0) h2::callThis<uint32_t>(0x004094D0, self, a);
            } else {
                if ((fl & 0x20) != 0) h2::callThis<uint32_t>(0x00409510, self, a);
            }
            count = h2::rd<uint32_t>(t, 0x1220);
            ++i;
            slot += 4;
        } while (i != count);
    }

    // 5. tail jmp 0x00408320 (HandleDebugOptions), entered with EAX = the last count read
    ZInputActions_Update_tgt = static_cast<uint32_t>(h2::resolveCall(0x00408320));
    return ZInputActions_Update_TailEax(self, count);
}

} // namespace h2::impl
