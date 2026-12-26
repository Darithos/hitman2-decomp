// FUN_005fa730 -- 0x005FA730 -- enginedatabase.cpp: an IMA ADPCM decoder step of a streamed sound (no name, no PS2 twin): decode up to `count` 16-bit samples into `out`,
// pulling 4-byte words from the object's 16 KB read buffer (refilled through 0x005FABD0), and keep the decoder state in the object between calls.
//
//   uint32_t FUN_005fa730(this /*ECX*/, int16_t* out /*EDX*/, uint32_t a1, uint32_t a2, uint32_t a3, int32_t blockLen, int32_t limit, int32_t count);   // RET 0x18
//   TRUE REGISTER CONVENTION: ECX = the decoder object and EDX = the output buffer are both inputs (EDX is read before written: `mov [esp+0x20],edx`), six stack dwords, RET 0x18
//   (written as __fastcall). a1 and a3 are not read. a2 is used twice: its full dword is the initial "pending sample" register EBX, its low byte the loop flag.
//   EAX = `count` as the function leaves it (the samples it could not produce; the original keeps it in its own argument slot: writes own arg slot, RET n so harmless).
//
//   object: +0x00 predictor, +0x04 step index, +0x08 nibble-block counter (0 = a block header comes next), +0x0C current nibble word, +0x10 nibble index (0..8),
//   +0x14 read pointer, +0x18 sample counter, +0x20 the read buffer, +0x4020 bytes left in it, +0x4024 the stream object (0x005FABD0's receiver, its +0x3B handed on).
//   Per block: a header dword (int16 predictor, byte step index) gives one sample, then `blockLen` nibble words of 8 samples each; samples are written in pairs (the even one is
//   held in EBX until the odd one is decoded); step table: .rdata 0x00662038 (int32, read for the current index); the step index is clamped to 0..88 after every nibble.
//   When the sample counter reaches `limit` (checked before each nibble word): with the loop flag set the counter restarts at 0 and decoding goes on; without it, the rest of
//   `out` (count samples) is zeroed (`rep stosd ; rep stosb`) and the function ends.
//
// Callee: 0x005FABD0 (__thiscall on [this+0x4024], four stack arguments, RET 0x10: (this+0x20, [stream+0x3B], &bytesRead, 0); it reads no EDX); its EAX is not used: the
// original reads the byte count it stored into the frame slot. The 4-byte local passed by address is all the room the original gives it (one dword slot of its frame).
// Alignment filler inside the size, not reproduced by this C++ version: `lea esp,[esp+0]` at 0x005FA83C (4 bytes, executed once per block-loop entry) and `lea ecx,[ecx+0]` at
// 0x005FA85D (3 bytes, executed on every nibble after the first of a word).
// Verified in the function lab (tests/lab/FUN_005fa730.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fa730(void* self, void* out, uint32_t /*a1*/, uint32_t a2, uint32_t /*a3*/, int32_t blockLen, int32_t limit, int32_t count) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    int32_t pred = h2::rd<int32_t>(o, 0x00);
    int32_t step = h2::rd<int32_t>(o, 0x04);
    int32_t blk = h2::rd<int32_t>(o, 0x08);
    uint32_t word = h2::rd<uint32_t>(o, 0x0C);
    int32_t nib = h2::rd<int32_t>(o, 0x10);
    uint32_t inPtr = h2::rd<uint32_t>(o, 0x14);
    int32_t cnt = h2::rd<int32_t>(o, 0x18);
    uint8_t* dst = static_cast<uint8_t*>(out);
    uint32_t ebx = a2;
    const uint8_t loopFlag = static_cast<uint8_t>(a2);

    // Fetch the next 4-byte word of the read buffer, refilling it when empty. false = the stream is gone or gave no bytes (the function ends).
    auto fetch = [&](uint32_t& w) -> bool {
        if (h2::rd<uint32_t>(o, 0x4020) == 0) {
            void* const stream = h2::rdp(o, 0x4024);
            if (stream == nullptr) return false;
            uint32_t got = 0;
            h2::callThis<uint32_t>(0x005FABD0, stream, (void*)(o + 0x20), h2::rd<uint32_t>(stream, 0x3B), (void*)&got, 0u);
            inPtr = (uint32_t)(uintptr_t)(o + 0x20);
            h2::wr<uint32_t>(o, 0x4020, got);
            if (got == 0) return false;
        }
        w = *reinterpret_cast<const uint32_t*>((uintptr_t)inPtr);
        inPtr += 4;
        h2::wr<uint32_t>(o, 0x4020, h2::rd<uint32_t>(o, 0x4020) - 4);
        return true;
    };

    for (;;) {
        if (count == 0) break;
        if (blk == 0) {                                           // block header: one sample, the predictor and the step index
            uint32_t h;
            if (!fetch(h)) break;
            pred = (int16_t)h;
            step = (int32_t)((h >> 16) & 0xFFu);
            h2::wr<uint16_t>(dst, 0, (uint16_t)h);
            dst += 2;
            --count;
            ++cnt;
            blk = 1;
            nib = 0;
        }
        if (blk >= blockLen + 1) { blk = 0; continue; }
        bool done = false, restart = false;
        while (!done && !restart) {                               // one nibble word per pass
            if (cnt >= limit) {
                if (loopFlag != 0) { cnt = 0; restart = true; break; }    // back to 0x005FA76E: mov [esp+0x18],edx with EDX = 0
                std::memset(dst, 0, (uint32_t)count * 2u);
                done = true;
                break;
            }
            for (; nib < 8; ++nib) {
                if (count < 1) { done = true; break; }
                if (nib == 0 && !fetch(word)) { done = true; break; }
                uint32_t e = word >> (((uint32_t)(nib & ~1) * 4u) & 31u);    // `shr eax,cl`: the CPU masks the count to 5 bits
                const uint8_t code = (nib & 1) ? (uint8_t)((uint8_t)e >> 4) : (uint8_t)(e & 0x0Fu);
                e = (e & 0xFFFFFF00u) | code;
                const int32_t s = h2::g<int32_t>(0x00662038 + 4u * (uint32_t)step);
                int32_t d = s >> 3;
                if (code & 4) d += s;
                if (code & 2) d += s >> 1;
                if (code & 1) d += s >> 2;
                if (code & 8) d = -d;
                int32_t v = d + pred;
                if (v > 0x7FFF) v = 0x7FFF;
                else if (v < -0x8000) v = -0x8000;
                if (nib & 1) {
                    if (count == 1) {
                        h2::wr<uint16_t>(dst, 0, (uint16_t)ebx);
                        ++cnt;
                        count = 0;
                    } else {
                        ebx |= (uint32_t)v << 16;
                        h2::wr<uint16_t>(dst, 2, (uint16_t)(ebx >> 16));
                        h2::wr<uint16_t>(dst, 0, (uint16_t)ebx);
                        dst += 4;
                        count -= 2;
                        cnt += 2;
                    }
                } else {
                    ebx = (uint32_t)v & 0xFFFFu;
                }
                const int32_t c3 = (int32_t)(e & 7u);
                step = (c3 < 4) ? step - 1 : step + c3 * 2 - 6;
                if (step > 0x58) step = 0x58;
                else if (step < 0) step = 0;
                pred = v;
            }
            if (done) break;
            ++blk;                                                // next nibble word of the block
            nib = 0;
            if (blk >= blockLen + 1) { blk = 0; break; }
        }
        if (done) break;
    }
    h2::wr<int32_t>(o, 0x00, pred);
    h2::wr<int32_t>(o, 0x10, nib);
    h2::wr<int32_t>(o, 0x04, step);
    h2::wr<int32_t>(o, 0x08, blk);
    h2::wr<uint32_t>(o, 0x0C, word);
    h2::wr<uint32_t>(o, 0x14, inPtr);
    h2::wr<int32_t>(o, 0x18, cnt);
    return (uint32_t)count;
}

} // namespace h2::impl
