# Hitman 2 script VM (interpreter FUN_005D7B20) - opcode notes

Read from a decompile of the interpreter. The operand lengths were checked with a linear-sweep disassembler: every code byte of 21 of 22 script
classes of one level decodes with them. Entries marked "guess" / "low" are not verified, and the meaning of the others should be checked before
you rely on it. Some opcodes (0x10, 0x2b) are described twice.

Additions:
- 0x16,0x18,0x1a,0x1c: float-variable op= float-immediate (ADD/SUB/MUL/DIV); operand u16 var ref + float32 (7 bytes total), mirror of int forms 0x17/0x19/0x1b/0x1d.
- 0x84, 0x85: no case in the switch -> default path (Script Exception: Invalid script opcode).
- VM facts: operand stack slot = 8 bytes (value + tag byte; tag 1=int, 2=float, 3=return address, 4=object). Variable ref u16: bit15 set = global/indirect (FUN_005E79E0), clear = frame offset. Jump/call targets are LOGICAL code offsets resolved by FUN_005E7880 through the class chain (+0x44 logical base, +0x50 real base, +0x98 link).



# Opcodes 0x00 .. 0x10 (interp_5D7B20.c lines 154-485)

Shared conventions used below: ip is already +1 when the body runs (line 152). Stack slot = 8 bytes (value +0, tag +4). "pop" = depth-1, tag cleared to 0. "POP-REL" = pop that also calls helper FUN_005820d0(slot) and, if tag==4, vtable slot +0x28 on the object word. Tags pushed: 1 = int, 2 = float. acc = fStack_214 (float accumulator, zeroed at line 116; in lines 154-485 only opcode 0x0D writes it).

### 0x00  NOP
- Operands: none. ip advanced only by the common +1.
- Stack: none -> none.
- Effect: does nothing; goes to the loop continue label.
- Evidence: lines 154-155 (`goto switchD_005d7c8f_caseD_0`).
- Confidence: high.

### 0x01  INC_VAR
- Operands: u16 variable ref at ip (read by FUN_005e6e20(0), line 157). Body adds +2 to ip (lines 163, 173, 181), so total instruction = 3 bytes. Low 16 bits = byte offset in frame; bit 15 (high bit of byte 1) set = global, resolved by FUN_005e79e0(word) (line 159).
- Stack: none -> none.
- Effect: increments the 32-bit int variable. Local: frame base param_1[0x23] + offset (line 178). Global: if its state byte (piVar15[1]) is 0 (uninitialised) it sets value=1 and state=1 instead of incrementing (lines 160-165); if state is neither 0 nor 1, calls g_pInt3Handler (or swi(3) if null) and skips the instruction (lines 166-174).
- Evidence: lines 156-182; helpers FUN_005e6e20 (operand decode), FUN_005e79e0 (global lookup, returns record {int value; byte state}).
- Confidence: medium (ip-advance: whether FUN_005e6e20 itself moves ip is not visible; the explicit +2 implies it does not).

### 0x02  DEC_VAR
- Operands: u16 variable ref, same encoding and +2 advance as 0x01.
- Stack: none -> none.
- Effect: decrements the int variable; uninitialised global is set to -1 and state=1 (lines 187-191) instead; invalid state goes to the int3/swi(3) path (lines 193-202).
- Evidence: lines 183-209.
- Confidence: medium (same caveat as 0x01).

### 0x03  POP_TEST_ACC
- Operands: none.
- Stack: pops 1 (POP-REL, value discarded) -> pushes 1 int (tag 1) = (acc == 0.0) ? 1 : 0. Only when cStack_210 (mode) is 1 or 2; any other mode value calls g_pInt3Handler (or swi(3)) and pushes nothing (lines 239-246).
- Effect: discards the top operand and pushes a boolean "accumulator is zero". Both mode-1 and mode-2 branches produce the same result.
- Evidence: lines 210-247 (mode set to 2 by 0x0D at line 426; mode 1 is set outside this range).
- Confidence: medium.

### 0x04  AND_INT
- Operands: none.
- Stack: pops 2 (top: POP-REL, discarded; second: int value B, tag cleared) -> pushes int 1 if (B != 0 && acc != 0.0) else 0 (tag 1).
- Effect: logical AND of the int value under the top with the accumulator. Note the top operand's value is never read.
- Evidence: lines 248-267 (test on line 261, pushes at 263-267 and LAB_005d7ec5 at 328-333).
- Confidence: medium.

### 0x05  OR_INT
- Operands: none.
- Stack: pops 2 (top POP-REL; second int B) -> pushes int 1 if (B != 0 || acc != 0.0) else 0 (tag 1).
- Effect: logical OR, integer test of B, float test of acc.
- Evidence: lines 268-286 (test line 281; push 0 at 284, push 1 via LAB_005d7f3c at 307-312).
- Confidence: medium.

### 0x06  OR_FLOAT
- Operands: none.
- Stack: pops 2 (top POP-REL; second read as float B, tag cleared) -> pushes int 1 if !(B == 0.0 && acc == 0.0), else 0 (tag 1).
- Effect: logical OR with float test on B (differs from 0x05 only for -0.0, where int and float tests disagree).
- Evidence: lines 287-313 (test line 300, pushes 302-304 / 308-312).
- Confidence: medium.

### 0x07  AND_FLOAT
- Operands: none.
- Stack: pops 2 (top POP-REL; second float B) -> pushes int 1 if (B != 0.0 && acc != 0.0) else 0 (tag 1).
- Effect: logical AND with float tests (float counterpart of 0x04).
- Evidence: lines 314-333 (test line 327; push 1 by jump to LAB_005d7ea9 at 262-267; push 0 at LAB_005d7ec5, 328-333).
- Confidence: medium.

### 0x08  BIT_NOT_ACC
- Operands: none.
- Stack: pops 1 (POP-REL, discarded) -> pushes int ~(uint)acc (tag 1). The popped value is not read.
- Effect: pushes bitwise complement of the accumulator truncated to uint.
- Evidence: lines 334-347 (push at 343-346).
- Confidence: medium.

### 0x09  BIT_AND
- Operands: none.
- Stack: pops 2 (top POP-REL; second B as uint) -> pushes int (B & (uint)acc) (tag 1).
- Effect: bitwise AND of the value under the top with the accumulator.
- Evidence: lines 348-366 (op at 364).
- Confidence: medium.

### 0x0A  BIT_OR
- Operands: none.
- Stack: pops 2 (top POP-REL; second B as uint) -> pushes int (B | (uint)acc) (tag 1).
- Effect: bitwise OR counterpart of 0x09.
- Evidence: lines 367-385 (op at 383).
- Confidence: medium.

### 0x0B  NEG_INT
- Operands: none.
- Stack: pops 1 int (tag cleared, no POP-REL helper or vtable call) -> pushes int -B (tag 1).
- Effect: integer negation of the top value.
- Evidence: lines 386-396 (negate at 394).
- Confidence: high.

### 0x0C  NEG_FLOAT
- Operands: none.
- Stack: pops 1 float (tag cleared, no release) -> pushes float -B (tag 2).
- Effect: float negation of the top value.
- Evidence: lines 397-406 (negate at 404, tag 2 at 405).
- Confidence: high.

### 0x0D  SAT_ACC_ONE_MINUS
- Operands: none.
- Stack: pops 1 (POP-REL, discarded) -> pushes float acc (tag 2) after updating acc.
- Effect: clamps acc to [0,1] (lines 416-423), replaces acc with 1 - acc (line 424), sets cStack_210 = 2 (mode, line 426), and pushes the new acc. This is the only opcode in this range that writes acc.
- Evidence: lines 407-430.
- Confidence: medium-high.

### 0x0E  FADD
- Operands: none.
- Stack: pops 2 (top POP-REL; second float B, tag cleared) -> pushes float (acc + B) (tag 2).
- Effect: float add of the accumulator and the value under the top.
- Evidence: lines 431-448 (add at 446, tag 2 at 447).
- Confidence: medium.

### 0x0F  IADD
- Operands: none.
- Stack: pops 2 (top POP-REL; second int B, tag cleared) -> pushes int (B + (int)acc) (tag 1).
- Effect: integer add; the accumulator is converted to int (truncation) and added to B.
- Evidence: lines 449-467 (add at 465, tag 1 at 466).
- Confidence: medium.

### 0x10  FSUB
- Operands: none.
- Stack: pops 2 (top POP-REL; second float B, tag cleared) -> pushes float (B - acc) (tag 2).
- Effect: float subtract, computed as second-from-top minus accumulator (line 483).
- Evidence: lines 468-485 (sub at 483, tag 2 at 484).
- Confidence: medium.

Observations for the whole group:
- No opcode in 0x00-0x10 changes ip except 0x01 and 0x02 (+2 operand skip). There are no jumps here.
- In 0x04-0x10 the top slot is only released, never read; the operand used is the second slot plus fStack_214. Whether the compiler always pushes a dummy top, or acc is meant to be the top, is not visible in this range and is worth checking against the next range.
- Tag convention seen: int results use tag 1, float results use tag 2.



# Opcodes 0x10 .. 0x24 (interp_5D7B20.c lines 468-859)

Helper semantics (verified): FUN_005e6e20(off) = u16 read at ip+off (ip not advanced by helper); FUN_005e6e30(off) = s32 at ip+off; FUN_005e6e60(off) = float at ip+off; FUN_005e79e0(ref) = resolves a u16 variable ref to an 8-byte slot pointer (bit 0x4000 selects stack-relative addressing, else table indexed by ~ref; bit 0x8000 is checked by the callers); FUN_005820d0(src) = Variant-style copy-assign of an 8-byte slot into the scratch object (in_ECX), releasing the old tag-4 object via vtable+0x28 and cloning a tag-4 source via vtable+0x24.

### 0x10  SUB_FLOAT
- Operands: none. ip advanced only past the opcode; `goto caseD_0` (next instruction).
- Stack: pops B (top), pops A -> pushes float (tag 2).
- Effect: copies B into the scratch accumulator (fStack_214), releases B's object if tag 4, then pushes float `A - scratch`.
- Evidence: lines 469-484 (pop B 469-471, copy 472, release 473-475, pop A 477-479, result 483).
- Confidence: medium (the scratch identity is inferred from the FUN_005820d0 call).

### 0x11  SUB_INT
- Operands: none; next instruction.
- Stack: pops B, pops A -> pushes int (tag 1).
- Effect: same B handling as 0x10; pushes int `A - (int)scratch`.
- Evidence: lines 486-504 (result 502, tag 1 at 503).
- Confidence: medium (same scratch assumption).

### 0x12  MUL_FLOAT
- Operands: none; next instruction.
- Stack: pops B, pops A -> pushes float (tag 2).
- Effect: pushes float `A * scratch` (B handled as in 0x10).
- Evidence: lines 505-522 (result 520, tag 2 at 521).
- Confidence: medium.

### 0x13  MUL_INT
- Operands: none; next instruction.
- Stack: pops B, pops A -> pushes int (tag 1).
- Effect: pushes int `A * (int)scratch`.
- Evidence: lines 523-541 (result 539, tag 1 at 540).
- Confidence: medium.

### 0x14  DIV_FLOAT
- Operands: none; next instruction.
- Stack: pops B, pops A -> pushes float (tag 2).
- Effect: pushes float `A / scratch`. No zero check in the decompile.
- Evidence: lines 542-559 (result 558, tag 2 at 557).
- Confidence: medium.

### 0x15  DIV_INT
- Operands: none; next instruction.
- Stack: pops B, pops A -> pushes int (tag 1).
- Effect: pushes int `A / (int)scratch`. No zero check; a zero divisor would hit a hardware trap.
- Evidence: lines 560-578 (result 577).
- Confidence: medium.

### 0x17, 0x19, 0x1b, 0x1d  ADD_VAR_INT, SUB_VAR_INT, MUL_VAR_INT, DIV_VAR_INT (one shared body, switch on uVar23)
- Operands: u16 variable ref at ip+0, then s32 immediate at ip+2. Total operand bytes 6; `*piVar20 += 6` on every path that does not hit the INT3 handler.
- Stack: none popped or pushed.
- Effect: the 0x8000 bit of the ref selects the path.
  - Frame path (bit clear): `frame[ref & 0xffff]` (int, no tag check) is updated in place as `+= imm` (0x17), `-= imm` (0x19), `*= imm` (0x1b), or `/= imm` (0x1d, no zero check).
  - Indirect path (bit 0x8000 set): the slot is resolved via FUN_005e79e0. For 0x17 and 0x19, if the slot tag is 0 it is assigned (`= imm` or `= -imm`, tag 1); if tag is 1 it is added to; any other tag hits the INT3 handler. 0x1b and 0x1d apply `*=` / `/=` directly with no tag check.
- Evidence: lines 674-707 (frame path, advance 705), 709-764 (indirect path; empty-tag assign 712-718, 0x19 negate 734-737, 0x1b 750-754, 0x1d 756-760, shared add 762-764).
- Confidence: high.

### 0x1e, 0x20, 0x22, 0x24  ADD_STACKREF_INT, SUB_STACKREF_INT, MUL_STACKREF_INT, DIV_STACKREF_INT (one shared body)
- Operands: s32 immediate at ip+0. Advance `*piVar20 += 4` on every path.
- Stack: pops 1 slot (the variable ref, tag cleared at 773). The popped slot's low 16 bits are the ref `uVar6`. The immediate is the RHS; nothing else is popped.
- Effect: the ref's 0x8000 bit selects the path.
  - Frame path (bit clear): `frame[uVar6] (int) op= imm`, where op is `+=` (0x1e), `-=` (0x20), `*=` (0x22), `/=` (0x24). The `-=` is computed as `+= (-imm)`-style via direct subtract, and `/=` has no zero check.
  - Indirect path (bit set): resolve via FUN_005e79e0(uVar6). For 0x1e and 0x20 an empty tag (0) assigns the value (tag 1). Tag 1 takes the shared add path (`*slot += imm`). Other tags hit INT3. 0x22 and 0x24 apply `*=` / `/=` with no tag check.
- Evidence: lines 765-775 (pop and tag clear), 776-802 (frame path, advance 800 and 780/786/792/797), 804-859 (indirect path; empty-tag assign 806-813, 0x20 negate 828-830, 844-849 mul, 850-855 div, shared add 857-859).
- Confidence: high.



# Opcodes 0x1e .. 0x95 (interp_5D7B20.c lines 765-1058)

Helper semantics used below:
- FUN_005e6e20(k): u16 at ip+k. FUN_005e6e30(k): s32 at ip+k. FUN_005e6e60(k): float at ip+k. FUN_005e6e50(): float at ip+0. FUN_005e6e40(): u32 at ip+0. (ip is not advanced by these.)
- FUN_005e79e0(ref): if ref & 0x4000, slot = stack_base + (u16[this+0x98] + (short)ref)*8; else slot = table[this+0x1e] + (~(ref|0x4000) & 0xffff)*8.
- FUN_005820d0(src): slot-assign into ECX target (ECX = accumulator fStack_214/cStack_210): releases old object if tag 4, copies value+tag, and if src tag 4 clones via vtable+0x24.
- Slot tags seen: 1 = int, 2 = float, 4 = object. Float writes set tag 2 (not 1).

### 0x1e, 0x20, 0x22, 0x24  ADDI / SUBI / MULI / DIVI on variable (int, popped ref)
- Operands: s32 immediate at ip+0 (4 bytes). ip += 4 after reading. Total instruction length 5 bytes.
- Stack: pops 1 (u16 variable ref in low 16 bits; its tag is cleared) -> pushes none.
- Effect: pops ref R. If R & 0x8000 == 0, direct frame slot: frame[R] = frame[R] OP imm (0x1e +, 0x20 -, 0x22 * as imm*frame, 0x24 /). If R & 0x8000 != 0, indirect slot S = FUN_005e79e0(R): for +/- an empty slot (tag 0) is initialised to (+/-)imm with tag set to 1; a tag-1 slot gets S += (+/-)imm; any other tag goes to the g_pInt3Handler/swi(3) path. For * and / the slot is updated in place with no tag check and no tag change.
- Evidence: lines 765-768 (labels), 769-771 (pop), 773-774 (clear tag, branch on 0x8000), 776-801 (direct cases 0/2/4/6, default at 798 = ip+=4), 804-859 (indirect: 805-812 add/store-if-empty, 813-816 tag checks, 825 break to add at 857-858; 827-829 sub uses -imm; 850-855 div). Helpers FUN_005e6e30, FUN_005e79e0.
- Confidence: high

### 0x1f, 0x21, 0x23, 0x25  ADDF / SUBF / MULF / DIVF on variable (float, popped ref)
- Operands: float immediate at ip+0 (4 bytes). ip += 4. Total instruction length 5 bytes.
- Stack: pops 1 (u16 variable ref; tag cleared) -> pushes none.
- Effect: pops ref R. Direct (R & 0x8000 == 0): frame[R] (float) = frame[R] OP imm (0x1f +, 0x21 -, 0x23 imm*frame, 0x25 /). Indirect (R & 0x8000 != 0): slot S = FUN_005e79e0(R); empty slot (tag 0) is set to imm with tag 2; a tag-2 slot gets S OP= imm (+ or -, * and / with no tag check); other tags go to the int3 path. Note: the empty-slot init on the indirect path sets tag 2 for 0x1f and 0x21 only, same as 0x1e logic.
- Evidence: lines 860-863 (labels), 864-868 (pop), 869-870 (branch), 872-900 (direct: 874-876 add, 883-884 sub, 888-890 mul, 895-897 div store), 902-906/907-924 (indirect add: tag 0 store at 908-912, tag 2 break, 932-941 int3 path), 927-931 sub, 943-949 mul, 950-956 div, 958-960 tag-2 add. Helper FUN_005e6e60, FUN_005e79e0.
- Confidence: high

### 0x26  FMAX (keep larger of top two numbers, pop one)
- Operands: none. ip is not advanced beyond the opcode byte (1 byte total).
- Stack: pops 2 (top A, then B) -> pushes 0 net if B is kept, else B is overwritten in place with float acc (tag 2). Net depth -1.
- Effect: pops A into the accumulator fStack_214 (via FUN_005820d0, releasing a previous object if any). If fStack_214 is the accumulator, then if B < acc, B's slot is overwritten with acc (value, tag 2). Result: B = max(B, A) and A is discarded.
- Evidence: lines 961-980. 962-964 pop, 965 FUN_005820d0 copy into accumulator, 966-969 release A if tag 4, 970-979 compare B < acc then store at LAB_005d8c8a (998-1003), 980 goto next (no ip change). Helper FUN_005820d0 (accumulator = ECX).
- Confidence: high

### 0x27  FMIN (keep smaller of top two numbers, pop one)
- Operands: none. 1 byte total.
- Stack: pops 2 (top A, then B) -> B overwritten with float acc (tag 2) only when acc < B. Net depth -1.
- Effect: pops A into accumulator fStack_214 (FUN_005820d0), releases A if object. If acc < B, B's slot gets acc with tag 2 (via LAB_005d8c8a). Result: B = min(B, A), A discarded.
- Evidence: lines 981-1005. 982-989 pop A and copy to accumulator, 990-991 compare acc < B, 992-1002 pop B and store acc (tag 2) at 998-1003, 1005 goto next. Helper FUN_005820d0.
- Confidence: high

### 0x28  FMAX_IMM_VAR (variable = max(variable, immediate float))
- Operands: u16 variable ref at ip+0 (2 bytes), float immediate at ip+2 (4 bytes). ip += 6.
- Stack: none.
- Effect: reads ref R. Direct (R & 0x8000 == 0): if frame[R] < imm then frame[R] = imm. Indirect (R & 0x8000 != 0): slot S = FUN_005e79e0(R); if imm > *S then *S = imm with tag 2 (no tag check on S).
- Evidence: lines 1006-1028. 1007 ref read, 1008-1019 indirect (1011 compare, 1014-1016 store + tag 2, 1017 ip+=6), 1020-1027 direct (1023 compare, 1026 store), 1028 ip+=6 (LAB_005d8d98 at 1047-1049). Helpers FUN_005e6e20, FUN_005e6e60, FUN_005e79e0.
- Confidence: high

### 0x29  FMIN_IMM_VAR (variable = min(variable, immediate float))
- Operands: u16 variable ref at ip+0 (2 bytes), float immediate at ip+2 (4 bytes). ip += 6.
- Stack: none.
- Effect: direct (R & 0x8000 == 0): if imm < frame[R] then frame[R] = imm. Indirect (R & 0x8000 != 0): compares imm against slot S = FUN_005e79e0(R), but the STORE goes to frame + (R & 0xffff), not to S (see note). The indirect path also sets no tag.
- Note: the indirect store target at line 1042 uses (uVar23 & 0xffff) + frame base, while the compare at line 1038 uses the slot pointer from FUN_005e79e0. This looks like a VM or decompile inconsistency (the 0x8000 bit stays in the offset). Verify against real game behaviour before relying on it.
- Evidence: lines 1029-1049. 1030 ref read, 1031-1036 direct compare and goto LAB_005d8d86 (1024-1027 store), 1037-1046 indirect compare at 1040 and store at 1042, 1047-1049 ip+=6. Helpers FUN_005e6e20, FUN_005e6e60, FUN_005e79e0.
- Confidence: medium (operand encoding high; indirect store target is anomalous)

### 0x2a  PUSH_FLOAT_IMM (push float constant)
- Operands: float32 immediate at ip+0 (4 bytes). ip += 4. Total 5 bytes.
- Stack: pushes 1 (float, tag 2) -> depth +1.
- Effect: reads 4 bytes at ip as float and pushes it onto the operand stack with tag 2.
- Evidence: lines 1050-1057. 1051 FUN_005e6e50 (float at ip, no offset), 1052-1055 push slot (value + tag 2), 1056 ip+=4. Helper FUN_005e6e50.
- Confidence: high

### 0x2b, 0x95  PUSH_INT_IMM (push 32-bit integer constant)
- Operands: u32 immediate at ip+0 (4 bytes). ip += 4 (decoded at LAB_005d7cb0, line 2341-2343). Total 5 bytes. 0x95 is an alias of 0x2b (same body).
- Stack: pushes 1 (tag 1, int) -> depth +1.
- Effect: reads 4 bytes at ip as u32 and pushes it onto the operand stack with tag 1.
- Evidence: lines 1058-1065. 1060 FUN_005e6e40 (u32 at ip), 1061-1064 push slot (tag 1), 1065 goto LAB_005d7cb0 (ip+=4). Helper FUN_005e6e40.
- Confidence: high



# Opcodes 0x2b .. 0x38 (interp_5D7B20.c lines 1058-1364)

Shared decoding (verified):
- `FUN_005e6e40()` = read u32 at ip, does not move ip.
- `FUN_005e6e20(0)` = read u16 at ip, does not move ip (low 16 bits = operand; bit 15 = indirect/global flag).
- `FUN_005e79e0(ref)`: if ref bit 14 set -> operand-stack slot at `[inst+0x2a] + (ushort[inst+0x98] + sext(ref)) * 8`; else global table `[inst+0x1e] + (0x3fff - (ref & 0x3fff)) * 8` (8-byte entries: value +0, tag +4).
- Bit 15 clear = local frame: `param_1[0x23] + (ref & 0xffff)`, 4-byte stride, no tag written.
- Pop/push: `sp = [inst+0x32]`; slot = `[inst+0x2a] + sp*8`.

### 0x2b, 0x95  PUSH_IMM32
- Operands: u32 immediate at ip (read by FUN_005e6e40); ip += 4 via LAB_005d7cb0 (5 bytes total).
- Stack: none -> pushes number (tag 1).
- Effect: pushes a 32-bit literal as a tag-1 number.
- Evidence: 1058-1065; FUN_005e6e40 = `*(uint*)ip`.
- Confidence: high.

### 0x2c  LOAD_REF_POP_T1
- Operands: none (ip not advanced beyond the opcode byte).
- Stack: pops 1 (its low 16 bits used as a variable ref; slot tag cleared) -> pushes number (tag 1).
- Effect: resolves the popped ref (negative as signed short -> FUN_005e79e0, else local frame), pushes the variable's 4-byte value.
- Evidence: 1066-1082.
- Confidence: high.

### 0x2d  LOAD_REF_POP_T2
- Operands: none.
- Stack: pops 1 (ref, as in 0x2c) -> pushes number (tag 2).
- Effect: identical to 0x2c but pushed tag is 2.
- Evidence: 1083-1099.
- Confidence: high.

### 0x2e  PUSH_VAR_T2
- Operands: u16 variable ref at ip; ip += 2 (3 bytes total).
- Stack: none -> pushes number (tag 2).
- Effect: pushes the value of the referenced variable (global via FUN_005e79e0 if bit 15 set, else local frame).
- Evidence: 1100-1113.
- Confidence: high.

### 0x2f, 0x88  PUSH_VAR_T1
- Operands: u16 variable ref at ip; ip += 2.
- Stack: none -> pushes number (tag 1).
- Effect: as 0x2e but pushed tag is 1.
- Evidence: 1114-1128.
- Confidence: high.

### 0x30  FTOL_PUSH_T1
- Operands: u16 ref at ip; ip += 2.
- Stack: none -> pushes int (tag 1).
- Effect: if bit 15 set, calls FUN_005e79e0(ref) and discards the result; then calls `__ftol()` and pushes its result. The float input to `__ftol` is not loaded anywhere in the decompile (it is implicit ST(0)), so the real source value is unknown.
- Evidence: 1129-1140.
- Confidence: low.

### 0x31  PUSH_VAR_INT_AS_FLOAT_T2
- Operands: u16 variable ref at ip; ip += 2.
- Stack: none -> pushes float (tag 2).
- Effect: reads a 4-byte variable as int (global or local), converts int->float, pushes with tag 2.
- Evidence: 1141-1155.
- Confidence: high.

### 0x32  STORE_POP_FLOAT
- Operands: u16 variable ref at ip; ip += 2.
- Stack: pops 1 (slot tag cleared) -> none.
- Effect: pops value and stores it as float into the variable. Local (bit 15 clear): shared body LAB_005d921a, no tag written. Global (bit 15 set): dest tag set to 2.
- Evidence: 1156-1173; shared tail LAB_005d921a at 1254-1257.
- Confidence: high.

### 0x33  STORE_POP_INT
- Operands: u16 variable ref at ip; ip += 2.
- Stack: pops 1 (slot tag cleared) -> none.
- Effect: pops value and stores its 4 bytes into the variable. Local: raw store, no tag. Global: calls `FUN_00567360(1)` first (role unknown, maybe a release/notify of the old value), then stores with dest tag 1.
- Evidence: 1174-1197.
- Confidence: medium (FUN_00567360 role unknown).

### 0x34  FTOL_STORE_POP_INT
- Operands: u16 variable ref at ip; ip += 2.
- Stack: pops 1 (slot tag cleared) -> none.
- Effect: converts a float via `__ftol()` and stores the int into the variable. The input to `__ftol` is implicit (ST(0)) and not loaded in the decompile. Global path also calls `FUN_00567360(1)` and sets dest tag 1.
- Evidence: 1198-1221.
- Confidence: low (float source unknown).

### 0x35  STORE_POP_INT_AS_FLOAT
- Operands: u16 variable ref at ip; ip += 2.
- Stack: pops 1 (slot tag cleared; value converted int->float) -> none.
- Effect: stores the float into the variable. Local: unconditional store via LAB_005d921a. Global: dest tag must be 0 or 2, otherwise `g_pInt3Handler` (or int3) is called and the store still happens; dest tag set to 2.
- Evidence: 1222-1259.
- Confidence: medium (Ghidra shows int->float conversion here, but 0x32 reinterprets the same slot as float; this disagreement is unresolved).

### 0x36  ADD_ASSIGN_FLOAT
- Operands: u16 variable ref at ip; ip += 2.
- Stack: pops 1 (slot tag cleared; value treated as int->float) -> none.
- Effect: global: dest tag 0 -> assign and set tag 2; dest tag 2 -> `+=`; other tag -> invalid handler, no store. Local: unconditional `+=` into frame float.
- Evidence: 1260-1293.
- Confidence: medium (same int/float ambiguity as 0x35).

### 0x37  ADD_ASSIGN_INT
- Operands: u16 variable ref at ip; ip += 2.
- Stack: pops 1 (slot tag cleared) -> none.
- Effect: global: dest tag 0 -> assign with tag 1; dest tag 1 -> int `+=`; other tag -> invalid handler, no store. Local: int `+=` into frame variable, no tag check.
- Evidence: 1294-1330.
- Confidence: high.

### 0x38  SUB_ASSIGN_FLOAT (negated-assign on tag 0)
- Operands: u16 variable ref at ip; ip += 2.
- Stack: pops 1 float (slot tag cleared) -> none.
- Effect: global: dest tag 0 -> store `-v`, tag 2; dest tag 2 -> `+= -v` (i.e. subtract); other tag -> invalid handler, no store. Local: `frame_float -= v`.
- Evidence: 1331-1364 (case 0x39 label begins at line 1365).
- Confidence: high.



# Opcodes 0x38-0x47 (part 05, interp_5D7B20.c lines 1331-1541)

Shared facts used below (verified in helpers):
- Operand word `W` = u16 at ip (FUN_005e6e20(0)). Bit 15 of W set = indirect: slot = FUN_005e79e0(W). Bit 15 clear = direct frame slot at `param_1[0x23] + (W & 0xffff)`.
- FUN_005e79e0(ref): if ref bit 14 set, slot = stack base (+0x2a) + (this[+0x98] + signed ref) * 8; else slot = table at this[+0x1e] + (~ref & 0x3fff) * 8. Slot = 8 bytes: value +0, tag +4.
- FUN_005820d0(src) is a copy-assign of a stack slot into the scratch slot (ECX = scratch, i.e. fStack_214 value / cStack_210 tag). If the destination tag is 4 it releases it (vtable +0x28); if the source tag is 4 it takes a copy (vtable +0x24).
- Opcode byte fetch advances ip by 1 before the switch. Operand bytes are consumed by the `*piVar20 = *piVar20 + 2` at the end of each case.

### 0x38  SUB_F_STORE
- Operands: u16 W at ip (ip += 2 total). Bit 15 selects indirect (FUN_005e79e0) or direct frame.
- Stack: pops float (top; tag cleared) -> none.
- Effect: `var -= popped` on a float variable. Indirect with tag 0: stores `-popped` as float and sets tag 2. Indirect with tag 2: `var += -popped`. Any other tag hits g_pInt3Handler. Direct: frame float `-= popped` with no tag change.
- Evidence: lines 1331-1364. Helpers: FUN_005e6e20, FUN_005e79e0.
- Confidence: high

### 0x39  SUB_I_STORE
- Operands: u16 W at ip (ip += 2 total), same bit-15 meaning as 0x38.
- Stack: pops int (top; tag cleared) -> none.
- Effect: integer version of 0x38. Indirect: pops value is negated; tag 0 stores `-popped` as int and sets tag 1; tag 1 does `var += -popped`; other tags hit g_pInt3Handler. Direct: frame int `-= popped`.
- Evidence: lines 1365-1402.
- Confidence: high

### 0x3a  MUL_F_STORE
- Operands: u16 W at ip (ip += 2 total).
- Stack: pops float (top; tag cleared) -> none.
- Effect: `var = popped * var` on a float variable. Neither path checks or changes the variable tag (indirect path does not look at tag at all).
- Evidence: lines 1403-1423.
- Confidence: high

### 0x3b  MUL_I_STORE
- Operands: u16 W at ip (ip += 2 total).
- Stack: pops int (top; tag cleared) -> none.
- Effect: `var = var * popped` on an int variable. No tag check or tag change on the indirect path. Direct frame path is the same op.
- Evidence: lines 1424-1444.
- Confidence: high

### 0x3c  DIV_F_STORE
- Operands: u16 W at ip (ip += 2 total when it completes).
- Stack: pops top value (copied into scratch fStack_214 / cStack_210 via FUN_005820d0; handle released if tag 4; slot tag cleared) -> none.
- Effect: if the scratch float is nonzero, `var /= scratch` on a float variable (indirect via FUN_005e79e0, direct via frame) and ip += 2. If scratch == 0.0, the switch `break`s without consuming the operand bytes, so ip is left at opcode+1 (what the post-switch code does with that is not verified).
- Evidence: lines 1445-1468.
- Confidence: high (the zero-divisor exit is medium: post-switch code not read)

### 0x3d  DIV_I_STORE
- Operands: u16 W at ip (ip += 2 total when it completes).
- Stack: pops top value (scratch copy via FUN_005820d0, same as 0x3c) -> none.
- Effect: integer divide: `var = var / (int)scratch`. The zero guard is on the float scratch (`!= 0.0`), not the truncated int, so a scratch in (-1,1) truncates to 0 and triggers a hardware integer divide fault. Same zero-exit break as 0x3c.
- Evidence: lines 1469-1492.
- Confidence: high (the trap is a reading of the code, not observed at runtime)

### 0x3e  MIN_STORE
- Operands: u16 W at ip (ip += 2 total, all paths).
- Stack: pops top value (scratch copy via FUN_005820d0) -> none.
- Effect: `var = min(var, scratch)`. Direct: writes scratch to the frame float only when var > scratch, no tag change. Indirect: writes scratch and sets tag 2 only when scratch < var (re-resolved via FUN_005e79e0). Equal values leave the variable alone.
- Evidence: lines 1493-1518 (write path 1509-1516, no-op target LAB_005d97c2 at 1538).
- Confidence: high

### 0x3f  MAX_STORE
- Operands: u16 W at ip (ip += 2 total, all paths).
- Stack: pops top value (scratch copy via FUN_005820d0) -> none.
- Effect: `var = max(var, scratch)`. Direct: writes scratch to the frame float only when var < scratch, no tag change. Indirect: writes scratch and sets tag 2 only when var < scratch.
- Evidence: lines 1519-1540 (indirect store path via LAB_005d9700 at 1511-1516, no-op target LAB_005d97c2 at 1538).
- Confidence: high

### 0x40, 0x42, 0x44, 0x46  ADDI / SUBI / MULI / DIVI_STACK (nested switch on opcode - 0x40)
- Operands: none (ip advances only by the opcode byte; the body does not add to ip). Shared body for 0x40-0x46 even opcodes at lines 1541-1634. The odd opcodes 0x41-0x47 are a separate case body starting at line 1635 and are NOT documented here.
- Stack: pops top value (scratch copy via FUN_005820d0, releases handle if tag 4, clears tag), then pops the next slot as a reference: its low 16 bits are the ref W, its tag cleared -> none.
- Effect: the second popped word is the reference W, with the same bit-15 meaning as the operand word elsewhere. Indirect (bit 15 set) uses FUN_005e79e0. Direct uses frame offset `W & 0xffff`.
  - 0x40 (int add): indirect with tag 0 stores the scratch as float bits and sets tag 1 (see note below); tag 1 does `var = (int)var + (int)scratch`; other tags hit g_pInt3Handler. Direct: frame `(int)var + (int)scratch`, stored back as float.
  - 0x42 (int sub): indirect with tag 0 stores `-(int)scratch` and sets tag 1; tag 1 does `var += -(int)scratch`. Direct: frame int `-= (int)scratch`.
  - 0x44 (int mul): `var = var * (int)scratch`, indirect and direct, no tag check or change.
  - 0x46 (int div): if scratch != 0.0, `var = var / (int)scratch` (indirect and direct); otherwise the case falls out and `break`s without the next-instruction goto, with ip already at opcode+1. Same int-truncation trap as 0x3d.
- Evidence: lines 1541-1544 (labels), 1545-1552 (pop value via FUN_005820d0, release), 1553-1557 (pop ref), 1558-1610 (indirect nested switch), 1611-1633 (direct nested switch), 1634 break. Helpers: FUN_005820d0, FUN_005e79e0.
- Confidence: medium. Two points are the decompiler's typing, not confirmed by runtime: (a) the 0x40 indirect tag-0 path stores the float scratch while setting tag 1, and the tag-1 path reads the variable as float and converts with `(int)` - the true semantics may be int-bit arithmetic; (b) the sub/div int paths use the same float-to-int conversion of scratch.


## Helper notes
- FUN_005dc120 is `MOV EAX, ECX; RET` (returns `this`). In the 0x41-0x47 body it returns the scratch slot address (`&fStack_214`), so the odd opcodes use scratch as their operand. This is inferred from FUN_005820d0 using ECX as its destination, not seen directly.
- FUN_005dc480(float*): stores `*src` into ECX with tag 2 if ECX tag 0; `+= *src` if tag 2; else g_pInt3Handler. Used by 0x43 indirect with the negated scratch.
- FUN_005dc4e0(float*): `*ECX = *src * *ECX` (no tag logic). Used by 0x45 indirect.
- FUN_005dc550(float*): `*ECX = *ECX / *src` (no zero guard). Used by 0x47 indirect, which has no `!= 0.0` check, unlike the direct 0x47 path.


# Opcodes 0x40 .. 0x4A (+0x77), interp_5D7B20.c lines 1541-1762

Shared facts used below (verified):
- Operand stack object = param_1+0x2a (base), depth at +0x32 (ECX of FUN_005dcff0/FUN_005dd030/FUN_005dceb0). Slot = 8 bytes: value dword +0, tag byte +4.
- Accumulator = `fStack_214` (float). FUN_005dd030(&fStack_214) at line 1716 passes it explicitly; tag is carried with it.
- FUN_005820d0(src): copies slot src (value + tag, addref via vtable +0x24 if tag 4) into the register-passed destination (ECX, not shown by the decompile). Used at 1548 and 1642 to copy the top slot into the accumulator.
- FUN_005dc120: `MOV EAX,ECX; RET` (identity getter). Returns the pointer that is in ECX at the call site; the decompile shows no return value, so the exact pointer is inferred from usage (the operand value, i.e. the accumulator).
- FUN_005e79e0(ushort ref): resolves a var ref. Bit 0x4000 set = indirect via param_1+0x2a and +0x98 (table-relative, 8-byte slots); clear = `param_1+0x1e` table, index `~(ref|0x4000)`, 8-byte slot (value + tag).
- Ip: only the pre-switch +1 is applied in every body below. No `*piVar20 += N` appears in 0x40-0x49. 0x4A/0x77 overwrite ip.

### 0x40, 0x42, 0x44, 0x46  ADD_INT / SUB_INT / MUL_INT / DIV_INT
- Operands: none. ip advanced only by the pre-switch +1.
- Stack: pops 2: top (value -> copied to accumulator fStack_214, tag copied, tag-4 object released) then second slot (16-bit var ref = low 16 bits of its value dword, tag cleared). Pushes none.
- Effect: `op = (opcode-0x40)/2` selects add/sub/mul/div. Var ref with bit 0x8000 set = global: resolved by FUN_005e79e0 to an 8-byte slot. Tag 0 (empty) -> stores the accumulator and sets tag 1 (int). Tag 1 -> arithmetic. Any other tag -> int3 handler. Ref without bit 0x8000 = frame local at param_1[0x23]+ref (plain dword, no tag). Typing differs per branch: the local add converts the target to int, adds, and stores as float; local sub/mul/div operate on the raw dword and the accumulator as int. Global sub is written as add of `-(int)acc`. Divide by 0.0 is a silent no-op (no write) in both branches.
- Evidence: lines 1541-1544 (labels), 1545-1551 (pop top / copy to accumulator / release), 1553-1557 (pop var ref), 1558-1610 (global path, int3 at 1571/1591), 1611-1633 (local path). Helpers: FUN_005820d0, FUN_005dd030 family (pop), FUN_005e79e0 (global resolve).
- Confidence: medium (exact accumulator identity inferred; FUN_005820d0 destination ECX not shown).

### 0x41, 0x43, 0x45, 0x47  ADD_FLT / SUB_FLT / MUL_FLT / DIV_FLT
- Operands: none. ip advanced only by the pre-switch +1.
- Stack: pops 2 (same as 0x40 group): top value -> accumulator, then 16-bit var ref from second slot. Pushes none.
- Effect: float compound assign. `op = (opcode-0x41)/2`. Global (bit 0x8000): case 0 (add) accepts tag 0 (stores acc, sets tag 2 = float) or tag 2 (add); other tags -> int3 handler. Sub/mul/div on globals go through helpers FUN_005dc480 (add-into-global, used with a negated temp `afStack_17c[2] = -acc` for sub), FUN_005dc4e0 (mul), FUN_005dc550 (div). These helpers are not decompiled here; global div has no zero check in this body. Local (frame float): `frame += / -= / *= / /= acc` using FUN_005dc120 for the operand. Local div is a no-op if acc == 0.0 (guard at 1707).
- Evidence: lines 1635-1638 (labels), 1639-1652 (pops, 0x8000 test), 1653-1690 (global switch, 1673-1687 helper calls), 1691-1714 (local switch, 1707 guard), 1714 break.
- Confidence: medium (global sub/mul/div helpers not decompiled).

### 0x48  STORE_MIN
- Operands: none. ip advanced only by the pre-switch +1.
- Stack: pops 2: top -> accumulator (FUN_005dd030, explicit dest &fStack_214), then 32-bit var ref via FUN_005dcff0 (tag cleared). Pushes none.
- Effect: `if (acc < var) var = acc` (raw dword copy into the variable, float compare). Local: frame var at (ref & 0xffff). Global (ref & 0x8000): resolved via FUN_005e79e0; the compare is `*pfVar11 < *pfVar17` (1729), store via FUN_005dc580 in the shared tail LAB_005d9b81 (2057-2059). Effect is "conditional store of the smaller value"; the global branch's operand orientation depends on FUN_005dc120 pointers not visible in the decompile.
- Evidence: lines 1715-1734; tail 2057-2059.
- Confidence: medium (global branch orientation low; local branch high).

### 0x49  STORE_MAX
- Operands: none. ip advanced only by the pre-switch +1.
- Stack: same as 0x48: pops accumulator value, then 32-bit var ref. Pushes none.
- Effect: `if (var < acc) var = acc` (max). Local: direct dword copy. Global: resolve with FUN_005e79e0, compare, then FUN_005dc580(value) to store (1737-1754).
- Evidence: lines 1735-1755 (local compare 1740, global compare 1748-1749, global store 1750-1752).
- Confidence: medium.

### 0x4A, 0x77  CALL_ABS
- Operands: one 4-byte operand at ip+1 (read by FUN_005e6e40 without advancing ip). The operand is a logical code offset; the target is `FUN_005e7880(operand)`. Ip is overwritten with the result (no +4 advance). Instruction length = 5 for the return address.
- Stack: pushes the return address (`pbVar26+5`, i.e. the address after this 5-byte instruction; pbVar26 = opcode address, confirmed at line 148) with tag 3 via FUN_005dceb0. Pushes 1. The stack is most likely the return stack at param_1+0x36 (the 0x4C RET pops from +0x36 with depth +0x3e), but that ECX is not visible at the call site.
- Effect: call. Maps the offset through the segment table at param_1+0x84 (FUN_005e7880: segment base +0x44, mapped address = seg+0x50 - seg+0x44 + offset) and jumps there. If no segment contains the offset, the int3 handler path (line 1758-1762) runs.
- Evidence: label 0x4A at 1756, 0x77 at 1757 (same body), body 1758-1762, helpers FUN_005dceb0 (push, tag 3), FUN_005e6e40 (read dword at ip), FUN_005e7880 (offset to address).
- Confidence: medium (return-stack identity inferred from 0x4C).



# Part 07: opcodes 0x4a..0x6b (interp_5D7B20.c lines 1756-2171)

Shared helper facts used below (verified):
- Operand read helpers (ip = `*piVar20`, already past the opcode): `FUN_005e6e20(n)` = u16 at ip+n; `FUN_005e6e30(n)` = u32 at ip+n; `FUN_005e6e40()` = u32 at ip; `FUN_005e6e60(n)` / `FUN_005e6e50()` = float at ip+n / ip.
- Operand stack object at `param_1+0x2a` (base) / depth `+0x32`; slot = 8 bytes, value at +0, tag byte at +4. Call/return stack object at `+0x36` (base) / depth `+0x3e`.
- Tags: 1 = int, 2 = float, 3 = return address, 4 = object (refcounted, vtable +0x24 addref / +0x28 release).
- `FUN_005dcff0()` = pop int (tag cleared). `FUN_005dd010()` = pop float. `FUN_005dd030(dst)` = pop top slot into `dst` (copy value+tag, release/addref objects). `FUN_005dced0(p)` = push int (tag 1). `FUN_005dcef0(p)` = push float (tag 2). `FUN_005dceb0(v)` = push raw value with tag 3 (return address). `FUN_005dcf50(p)` = push copy of slot `p`. `FUN_005dc060(1)` = clear accumulator slot (release object).
- `FUN_005dd090(n)` = address of the slot n below the top (peek, no pop). `FUN_005dc120()` = pass-through (no visible return; in every use it returns the pointer/value left in EAX by the preceding helper, so treat as "the pointer just produced").
- `FUN_005e7880(off)` = bytecode offset -> absolute code address (segment table at this+0x84). All jump/call targets are offsets resolved through it.
- `FUN_005e6620(state)` = state transition: if flag bit 0x80 at this+0x9b is clear, unwinds both stacks, clears u16 at +0x98, and sets ip (+0x94) = `FUN_005e7880(state)` (calling FUN_005e85e0 if state != current at +0x5a). If the bit is set, stores the target into the pending slot at +0x28 instead.
- `FUN_005dd3f0()` = `(word at this+6) & 0x8000` (flag test).
- `FUN_005e79e0(ref)`: if ref bit 14 (0x4000) set -> operand-stack slot relative to the u16 at +0x98 plus signed ref; else global 8-byte slot in the table at +0x1e indexed by `~ref`.
- `FUN_005dc560(p)` = store value to slot, tag 1 (int). `FUN_005dc580(p)` = store value, tag 2 (float). Frame stores (`*(frame + off)`) write raw 4 bytes with no tag.
- Variable ref u16: low 16 bits = frame offset if bit 15 clear; bit 15 set = indirect (resolved via FUN_005e79e0).
- `FUN_005dd310(idx)` / `FUN_005dd8f0(idx)`: per-script entry table at this+0x100, count at this+0xfc; index is u16. Out of range -> int3 path.

### 0x4a, 0x77  CALL32
- Operands: u32 offset at ip+0 (ip advanced by 4 total; return address = opcode+5).
- Stack: none on the operand stack. Pushes return address (tag 3) onto the call stack.
- Effect: pushes return address (opcode+5) on the call stack, then sets ip = FUN_005e7880(u32 operand). Plain near call to a script offset.
- Evidence: lines 1756-1762; FUN_005dceb0 (push tag 3), FUN_005e6e40, FUN_005e7880.
- Confidence: high.

### 0x4b  CALL_TABLE
- Operands: u16 index at ip+0 (ip advanced by 2; return address = opcode+3).
- Stack: none.
- Effect: pushes return address (opcode+3, tag 3) on the call stack, then jumps to the entry-table target for the u16 index (FUN_005dd8f0 -> FUN_005e7880 of table[idx]). Out-of-range index hits the int3 path.
- Evidence: lines 1763-1768; FUN_005dd8f0 (bounds check vs +0xfc, table at +0x100), FUN_005dceb0.
- Confidence: medium (FUN_005dd8f0 returns void; the new ip is taken from EAX pass-through).

### 0x4c  RET
- Operands: none (ip advanced by 0 beyond the opcode).
- Stack: pops call-stack entry (tag 3) -> ip.
- Effect: pops the return address from the call stack, clears its tag, sets ip to it.
- Evidence: lines 1769-1775 (call stack at +0x36 base, depth +0x3e).
- Confidence: high.

### 0x4d  DROP_N
- Operands: u32 count at ip+0 (ip += 4).
- Stack: pops N slots (any tags) -> none. Objects in dropped slots are released.
- Effect: discards the top N operand-stack slots (count = u32 operand), releasing object references.
- Evidence: lines 1776-1781; FUN_005dd0c0 (loops popping while depth > depth-N, releasing tag 4 via vtable +0x28).
- Confidence: high.

### 0x4e  JMP32
- Operands: u32 offset at ip+0 (ip replaced; no fall-through advance).
- Stack: none.
- Effect: unconditional jump: ip = FUN_005e7880(u32 operand). Body is the shared label `switchD_005d7c8f_caseD_4e` (line 2350).
- Evidence: lines 1782-1783 and 2350-2353.
- Confidence: high.

### 0x4f  JNZ_OPT_POP
- Operands: u32 target at ip+0; u32 pop-flag at ip+4 (ip += 8 when not taken).
- Stack: flag==0: peeks top slot as int (not popped). flag!=0: pops top as int. (The 4th byte operand decides peek vs pop.)
- Effect: if the condition int != 0, ip = FUN_005e7880(target); otherwise ip += 8.
- Evidence: lines 1784-1798; FUN_005e6e30(4) for the flag, FUN_005dd090(0) for the peek address, FUN_005dcff0 for the pop.
- Confidence: medium (peek/pop semantics inferred from the flag branch; the peek target via FUN_005dc120 pass-through).

### 0x50  JZ_OPT_POP
- Operands: u32 target at ip+0; u32 pop-flag at ip+4 (ip += 8 when not taken).
- Stack: same as 0x4f (flag==0 peek, else pop) -> condition int.
- Effect: if the condition int == 0, ip = FUN_005e7880(target); otherwise ip += 8.
- Evidence: lines 1799-1818 (LAB_005d9d4c at 1815 is the ip+=8 path).
- Confidence: medium (same reasoning as 0x4f).

### 0x51  JZ_POP_YIELD
- Operands: u32 target at ip+0 (ip += 4 when not taken).
- Stack: pops int -> none.
- Effect: pops int; if zero, ip = FUN_005e7880(target) and jumps to `caseD_7c` (line 2413), which sets cStack_1fd = 1 so the top-of-loop check at line 126 yields for this tick. If nonzero, ip += 4.
- Evidence: lines 1819-1828, 2413-2415.
- Confidence: medium (the yield-on-taken-branch is read from the caseD_7c flag; the tick-end effect is inferred from line 126).

### 0x52  GOTO_STATE_IMM
- Operands: u32 state/offset at ip+0.
- Stack: none.
- Effect: value = u32 operand; calls FUN_005e6620(value) (state transition: unwind both stacks, set ip to FUN_005e7880(value) when unlocked, or store as pending at this+0x28 when the bit 0x80 lock is set). Then, if `FUN_005dd3f0()` (bit 0x8000 at this+6) is set, ip += 4; otherwise ip is left as the transition set it.
- Evidence: lines 1829-1841 (shared body at 1835-1841); FUN_005e6620; FUN_005dd3f0.
- Confidence: low (the ip+4 predicate interaction with the transition is not fully resolved).

### 0x53  GOTO_STATE_LOCAL
- Operands: u32 frame offset at ip+0 (ip += 4 if predicate set).
- Stack: none.
- Effect: value = raw u32 at (frame base + operand); same transition path as 0x52 (FUN_005e6620(value) then the bit-0x8000 predicate).
- Evidence: lines 1832-1841 (shares LAB_005d9da1).
- Confidence: low (same predicate uncertainty as 0x52).

### 0x54  GOTO_STATE_TABLE
- Operands: u16 index at ip+0 (ip += 2 if predicate set).
- Stack: none.
- Effect: value = entry-table value at u16 index (FUN_005dd310, raw table word, not resolved), then FUN_005e6620(value) and the predicate as in 0x52.
- Evidence: lines 1842-1850; FUN_005dd310 (table at +0x100, count +0xfc).
- Confidence: low (predicate and table-value semantics not fully verified).

### 0x55  CMP_LT_INT
- Operands: none.
- Stack: pops top (into accumulator fStack_214 via FUN_005dd030), pops next as int D. Pushes int 1 if D < top, else 0. -> pushes int (tag 1).
- Effect: integer less-than, left = deeper operand, right = top.
- Evidence: lines 1851-1863 (`if (iVar22 < *piVar20)` push 1).
- Confidence: medium (the accumulator pointer via FUN_005dc120 is a pass-through).

### 0x56  CMP_GT_INT
- Operands: none.
- Stack: pops two ints -> pushes int 1 if D > top else 0.
- Effect: integer greater-than (left deeper, right top).
- Evidence: lines 1864-1876.
- Confidence: medium.

### 0x57  CMP_LE_INT
- Operands: none.
- Stack: pops two ints -> pushes int 1 if D <= top else 0.
- Effect: integer less-or-equal.
- Evidence: lines 1877-1889.
- Confidence: medium.

### 0x58  CMP_GE_INT
- Operands: none.
- Stack: pops two ints -> pushes int 1 if D >= top else 0.
- Effect: integer greater-or-equal.
- Evidence: lines 1890-1902.
- Confidence: medium.

### 0x59  CMP_EQ_INT
- Operands: none.
- Stack: pops two ints -> pushes int 1 if equal else 0.
- Effect: integer equality.
- Evidence: lines 1903-1915.
- Confidence: medium.

### 0x5a  CMP_NE_INT
- Operands: none.
- Stack: pops two ints -> pushes int 1 if not equal else 0.
- Effect: integer inequality.
- Evidence: lines 1916-1928.
- Confidence: medium.

### 0x5b  CMP_LT_FLOAT
- Operands: none.
- Stack: pops two floats (top via accumulator, deeper via FUN_005dd010) -> pushes int 1 if D < top else 0.
- Effect: float less-than.
- Evidence: lines 1929-1941 (`if (T <= D)` push 0 else push 1).
- Confidence: medium.

### 0x5c  CMP_GT_FLOAT
- Operands: none.
- Stack: pops two floats -> pushes int 1 if D > top else 0.
- Effect: float greater-than.
- Evidence: lines 1942-1954.
- Confidence: medium.

### 0x5d  CMP_LE_FLOAT
- Operands: none.
- Stack: pops two floats -> pushes int 1 if D <= top else 0.
- Effect: float less-or-equal (Ghidra's `(a<b)==(a==b)` idiom).
- Evidence: lines 1955-1967.
- Confidence: medium.

### 0x5e  CMP_GE_FLOAT
- Operands: none.
- Stack: pops two floats -> pushes int 1 if D >= top else 0.
- Effect: float greater-or-equal.
- Evidence: lines 1968-1980.
- Confidence: medium.

### 0x5f  CMP_EQ_FLOAT
- Operands: none.
- Stack: pops two floats -> pushes int 1 if equal else 0.
- Effect: float equality.
- Evidence: lines 1981-1993.
- Confidence: medium.

### 0x60  CMP_NE_FLOAT
- Operands: none.
- Stack: pops two floats -> pushes int 1 if not equal else 0.
- Effect: float inequality.
- Evidence: lines 1994-2006.
- Confidence: medium.

### 0x61  STORE_IMM_INT_REFSTACK
- Operands: u32 immediate value at ip+0 (ip += 4).
- Stack: pops one int = variable ref (u16 + indirect bit) -> none.
- Effect: pops a variable reference; stores the immediate u32 into it. Frame ref: raw store. Indirect ref: FUN_005e79e0 slot, tag 1.
- Evidence: lines 2007-2021; FUN_005dcff0 (ref pop), FUN_005e6e40 (immediate), FUN_005dc560 (tag 1 store).
- Confidence: high.

### 0x62  STORE_IMM_FLOAT_REFSTACK
- Operands: float immediate at ip+0 (ip += 4).
- Stack: pops one int = variable ref -> none.
- Effect: pops a variable ref; stores the immediate float bits into it. Frame ref raw; indirect ref via FUN_005e79e0 slot with tag 2.
- Evidence: lines 2022-2036; FUN_005e6e50, FUN_005dc580.
- Confidence: high.

### 0x63 (99)  STORE_INT
- Operands: none.
- Stack: pops value (top, via accumulator FUN_005dd030), then pops ref (int) -> none.
- Effect: value -> variable ref. Frame ref: raw copy. Indirect ref: FUN_005e79e0 slot, tag 1.
- Evidence: lines 2037-2048; FUN_005dd030, FUN_005dcff0, FUN_005dc560.
- Confidence: high.

### 0x64 (100)  STORE_FLOAT
- Operands: none.
- Stack: pops value (top), pops ref -> none.
- Effect: same as 0x63 but indirect writes use FUN_005dc580 (tag 2). Shares the indirect path with `LAB_005d9b81` (line 2057).
- Evidence: lines 2049-2061.
- Confidence: high.

### 0x65  STORE_IMM_FLOAT_INLINEREF
- Operands: u16 variable ref at ip+0; float immediate at ip+2 (ip += 6).
- Stack: none.
- Effect: stores immediate float into the inline-referenced variable. Frame ref: raw; indirect: FUN_005e79e0 slot, tag 2.
- Evidence: lines 2062-2076; FUN_005e6e20(0), FUN_005e6e60(2).
- Confidence: high.

### 0x66  STORE_IMM_INT_INLINEREF
- Operands: u16 variable ref at ip+0; u32 immediate at ip+2 (ip += 6).
- Stack: none.
- Effect: stores immediate u32 into the inline-referenced variable. Frame raw; indirect slot tag 1.
- Evidence: lines 2077-2091; FUN_005e6e20(0), FUN_005e6e30(2).
- Confidence: high.

### 0x67  MOVE_VAR_FLOAT
- Operands: u16 dest ref at ip+0; u16 src ref at ip+2 (ip += 4).
- Stack: none.
- Effect: copies a 4-byte variable value from src ref to dest ref. Frame-to-frame copy; indirect source is read through FUN_005e79e0; indirect destination writes with tag 2 (FUN_005dc580).
- Evidence: lines 2092-2116.
- Confidence: high.

### 0x68  MOVE_VAR_INT
- Operands: u16 dest ref at ip+0; u16 src ref at ip+2 (ip += 4).
- Stack: none.
- Effect: same copy as 0x67 but indirect writes use tag 1 (FUN_005dc560). Indirect-to-indirect value comes from the undecompiled helper FUN_005dc590.
- Evidence: lines 2117-2149 (shared frame copy at `LAB_005da59a`, line 2129-2132).
- Confidence: medium (FUN_005dc590 not decompiled).

### 0x69  TRAP
- Operands: none.
- Stack: none.
- Effect: debug trap: if g_pInt3Handler is null, executes int3 (hardware break); otherwise calls g_pInt3Handler and continues.
- Evidence: lines 2150-2157.
- Confidence: high.

### 0x6a  INT_TO_FLOAT
- Operands: 4 bytes at ip+0 are skipped (ip += 4) and never read.
- Stack: pops int -> pushes float (tag 2).
- Effect: converts the popped int to float and pushes it. The 4-byte operand is unused.
- Evidence: lines 2158-2163; FUN_005dcff0, FUN_005dcef0.
- Confidence: high (operand unused is a fact from the code; its purpose unknown).

### 0x6b  SWAP2
- Operands: none.
- Stack: pops top and next -> pushes them back in swapped order.
- Effect: swaps the top two operand-stack slots (copies via FUN_005dd030 / FUN_005dcf50, releases accumulators with FUN_005dc060).
- Evidence: lines 2164-2171; FUN_005dd030, FUN_005dcf50, FUN_005dc060.
- Confidence: medium (net effect inferred from pop-pop-push-push).



### 0x6b  SWAP
- Operands: none. ip advanced by 1 (opcode only).
- Stack: pops 2 (top A, then B) -> pushes A, then B. Net: top two entries swapped.
- Effect: swaps the top two operand-stack values.
- Evidence: lines 2164-2171. FUN_005dd030 = pop top into a destination; FUN_005dcf50 = push copy of a value; FUN_005dc060(1) = release/clear tag of the temp.
- Confidence: high

### 0x6c  SWITCH_INT
- Operands: 8-byte header at op+1: s32 N (entry count) at op+1, s32 default target at op+5 (-1 = none). Then N entries of 8 bytes from op+9: {s32 key, s32 target}. ip = op+9 after the header.
- Stack: pops 1 (int key, held in accumulator fStack_214) -> none.
- Effect: scans entries in order; first key == popped value jumps to FUN_005e7880(target). No match: jumps to default if not -1, else falls through to op+9+8N.
- Evidence: lines 2172-2197. FUN_005e6e40() = dword at ip, FUN_005e6e30(k) = dword at ip+k (neither advances ip). FUN_005e7880 = code-offset to absolute ip resolver. FUN_005dc120 returns pointer to accumulator (inferred from use).
- Confidence: high

### 0x6d  SWITCH_FLOAT_THRESHOLD
- Operands: 8-byte header: s32 N at op+1 (bytes op+5..op+8 not read on N>0 path). Then N entries of 8 bytes from op+9: {float threshold, s32 target}.
- Stack: pops 1 (float, into accumulator) -> none.
- Effect: for each entry in order, if accumulator < threshold jump to its target. If none matches, jumps to the target field of the last entry (ip-4 after loop). N=0 reads the dword at op+5. Behaves like an if/elif chain with a fallback to the last target.
- Evidence: lines 2198-2224. FUN_005e6e50() = float at ip (no advance). The fallback choice is inferred from the ip-4 arithmetic.
- Confidence: medium

### 0x6e  SLEEP_STACK
- Operands: none. ip advanced by 1.
- Stack: if not busy: pops 1 int (flag, top) via FUN_005dcff0, then pops 1 float (duration) via FUN_005dd010 -> none. Busy path pops 2 and discards (FUN_005dcfc0 x2).
- Effect: flag 0 -> wait status code 3; nonzero -> status 2 plus suspend flag. Wake time = now (virtual getter at object vtable+4) + duration (FUN_005dd8b0). Busy path logs "Unable to perform 'sleep'" and exits without advancing ip.
- Evidence: lines 2225-2244 (error exit 2264-2270). FUN_005dd3f0 = busy bit (status word +6, bit 15). FUN_005dd810(code) = sets low nibble of status word +6.
- Confidence: medium

### 0x6f  SLEEP_IMM
- Operands: 8 bytes: s32 flag at op+1, float duration at op+5. ip += 8.
- Stack: none -> none.
- Effect: same as 0x6e with immediate operands: flag 0 -> status 3, else status 2 plus suspend; wake time = now + duration. Busy path logs the sleep error without advancing ip.
- Evidence: lines 2245-2271 (operand reads at 2248 and 2252 with ip += 4 between them).
- Confidence: high

### 0x70  WAIT_EVENT
- Operands: none. ip advanced by 1.
- Stack: none -> none.
- Effect: not busy: reads current status code (FUN_005dd440, low nibble of +6); sets code 5 if it was 3, else 4; sets suspend flag. Busy path logs "Unable to perform 'waitforevent'" and does not advance ip.
- Evidence: lines 2272-2289.
- Confidence: medium

### 0x71  WAIT_NAMED_EVENT
- Operands: inline NUL-terminated string at op+1. ip advances past it (length+1 bytes).
- Stack: none -> none.
- Effect: stores the string pointer at instance+0x0E and sets the per-tick budget uStack_108 = 100000000 (ends the tick). Busy path logs "Unable to perform 'waitfornamedevent'" and sets the same budget.
- Evidence: lines 2290-2318. Inline-length computation at 2303.
- Confidence: medium

### 0x72  HOLD_COUNTER
- Operands: s32 at op+1. ip += 4.
- Stack: none -> none.
- Effect: stores the immediate into iStack_104. The dispatch loop decrements iStack_104 once per pass and skips the suspend/budget exit while it is non-zero. So it holds execution for N passes; the exact purpose is not established.
- Evidence: lines 2319-2322. Use sites: 121, 126, 145-146, 2898, 2937, 2978.
- Confidence: low

### 0x73  JUMP
- Operands: s32 target at op+1 (code offset). s32 result index at op+5. 8 bytes; ip is set absolute, not advanced.
- Stack: none -> none.
- Effect: if the index is >= 0, writes it to the result slot (FUN_005dd8e0). Then unconditional jump to FUN_005e7880(target).
- Evidence: lines 2323-2332.
- Confidence: high

### 0x74  SET_START_STATE
- Operands: s32 state id at op+1. ip += 4.
- Stack: none -> none.
- Effect: stores the id at instance+0x0A. -1 means unset; 0x78 checks this.
- Evidence: lines 2333-2337. Consumers at 2360, 2364, 2376 (+10 checks).
- Confidence: high

### 0x75  JUMP_IF_RESULT_1
- Operands: s32 target at op+1. ip += 4 when not taken.
- Stack: none -> none.
- Effect: if the result slot (FUN_005dd8e0) == 1, jumps to target; otherwise skips the operand.
- Evidence: lines 2338-2343 and the shared jump body at 2350-2353.
- Confidence: high

### 0x76  JUMP_IF_RESULT_NOT_1
- Operands: s32 target at op+1. ip += 4 when result == 1.
- Stack: none -> none.
- Effect: if the result slot == 1, skips the operand; otherwise jumps to target.
- Evidence: lines 2344-2355.
- Confidence: high

### 0x78  START_STATEMACHINE
- Operands: none. ip advanced by 1.
- Stack: if FUN_0040c960() (instance+8) != 0: pops 1 int and uses it directly as new ip (no resolver). Otherwise none.
- Effect: otherwise sets status code 1. If start state (+0x0A) is -1: logs "ERROR: No setStartState..." and suspends. Else FUN_005e6620(start) flushes operand and frame stacks, performs the state change, and sets ip to the resolved start code.
- Evidence: lines 2356-2383. FUN_005e6620 decompile: clears stacks (+0x32, +0x3e), compares target with current state at +0x5a, sets ip via FUN_005e7880; if instance+0x9b bit 7 is set it only stores the target at +0x0A.
- Confidence: medium

### 0x79  EVENT_CALL_OR_SKIP
- Operands: s32 event key at op+1. s32 result index at op+5 (stored if >= 0). 8 bytes total; ip is advanced by the callee.
- Stack: none -> none.
- Effect: looks up the event key (FUN_005e9160). Found: jump to its handler code. Not found: ip += 8 (skip).
- Evidence: lines 2384-2392. FUN_005e6590 decompile gives the found/not-found behaviour.
- Confidence: medium

### 0x7a  WAIT_VAR_EVENT
- Operands: u16 variable id at op+1 (FUN_005e6e20(0)). s32 result index at op+3 (stored if >= 0). 6 bytes; ip not advanced in the body.
- Stack: none -> none.
- Effect: maps the variable id through a table (FUN_005dd310) and looks it up as an event (FUN_005e65e0). Found: ip set to handler. Not found: sets suspend flag and leaves ip unchanged, so the opcode retries on the next pass.
- Evidence: lines 2393-2405.
- Confidence: medium

### 0x7b  SET_DONE_SUSPEND
- Operands: none. ip advanced by 1.
- Stack: calls FUN_005dd3f0 (busy check, result discarded) -> none.
- Effect: sets status bit 0x4000 (FUN_005dd410) and the suspend flag. Body is shared with the error exit at LAB_005dab5e.
- Evidence: lines 2406-2411.
- Confidence: medium

### 0x7c  YIELD
- Operands: none. ip advanced by 1.
- Stack: none -> none.
- Effect: sets the suspend flag (cStack_1fd = 1), ending execution for this pass.
- Evidence: lines 2412-2415.
- Confidence: high

### 0x7d  SPAWN
- Operands: s32 id at op+1. ip += 4.
- Stack: none -> none.
- Effect: calls FUN_005dc790(instance, id). That allocates an 0xB4-byte object and registers it in the instance's child list and a manager list. Higher-level meaning not established.
- Evidence: lines 2416-2420. FUN_005dc790 decompile.
- Confidence: low

### 0x7e  ARRAY_INDEX_CHECK
- Operands: 12 bytes: s32 stride at op+1, s32 base at op+5, s32 length-slot frame offset at op+9. ip += 12 on both paths.
- Stack: pops 1 int (index, into accumulator) -> on success pushes 1 number (tag 1).
- Effect: if index < 0 or index >= frame[op+9], raises script exception "Invalid array index" (logger vtable+0x14, then int3 handler). Otherwise pushes index*stride + op+5 + op+9.
- Evidence: lines 2421-2453. FUN_005dced0 = push number. op+9 is used both as a frame offset (length read) and as an addend.
- Confidence: medium

### 0x7f  PUSH_STATE_ID
- Operands: none. ip advanced by 1.
- Stack: none -> pushes 1 int (tag 1).
- Effect: pushes the dword at instance+0x5A, which FUN_005e6620 treats as the current state id.
- Evidence: lines 2454-2457. FUN_005dced0 = push; FUN_005e6620 compares against +0x5a.
- Confidence: medium



# Part 09: interp_5D7B20.c lines 2454-2668 (opcodes 0x7f .. 0x8c)

Shared helper conventions used below (verified by Ghidra decompile of the helpers):
- Operand stack slot = 8 bytes: value at +0, tag byte at +4. Tag 0 = empty, 1 = number, 2 = float (inferred from 0x86 usage), 4 = object handle.
- FUN_005dced0(int*): push int (tag 1). FUN_005dcef0(float*): push float (tag 1, assumed by analogy, not decompiled). FUN_005dcf10(obj): push object handle (tag 4), value taken from obj vtable+0x24, obj vtable+0x28 = release.
- FUN_005dd030(dest): pop top slot into dest (releases old dest if tag 4). Used as "pop into scratch fStack_214".
- FUN_005dcff0(): pop top as int (returns value). FUN_005dd010(): pop top as float (inferred, not decompiled).
- FUN_005e6e20(off): reads u16 at ip+off (low word of return). Does not advance ip.
- FUN_005e79e0(var): resolves a 16-bit variable ref. Bit 0x4000 set -> stack-style table at this+0x2a, index this[0x98]+(short)var, 8-byte slots. Bit clear -> table at this+0x1e, index ~(var|0x4000).
- FUN_005820d0(src): copy-assign slot (preserves tag; object handles are re-acquired via vtable+0x24).
- FUN_00569060(obj): set slot to object handle (tag 4) from obj vtable+0x24.
- FUN_005dc060(1): clear the current slot, releasing it if tag 4.
- Frame base = param_1[0x23]. Operand-stack depth = *(int*)(param_1+0x32), capacity = *(int*)(param_1+0x2e).
- FUN_005dc120 is decompiled by Ghidra as a void no-op stub; callers use its return value as a slot pointer, so the pointer-returning convention is unresolved (see caveats).

### 0x7f  PUSH_INSTANCE_DWORD (guess)
- Operands: none. ip advances only past the opcode byte (instruction length 1).
- Stack: none -> int (tag 1).
- Effect: pushes the 4-byte dword stored in the script instance at byte offset +0x5a as an int.
- Evidence: lines 2454-2457 (uStack_14c = *(u32*)(param_1+0x5a); FUN_005dced0(&uStack_14c)).
- Confidence: medium (push is clear; the meaning of the field at +0x5a is unknown).

### 0x80  STORE_VAR_POP (guess)
- Operands: u16 variable ref at ip+1 (read via FUN_005e6e20(0)). ip += 2 after the operand (instruction length 3). Bit 15 clear = frame offset (low 16 bits, added to param_1[0x23]). Bit 15 set = indirect/global slot resolved via FUN_005e79e0.
- Stack: pops 1 value (any tag, via FUN_005dd030 into scratch fStack_214) -> none.
- Effect: pops the top value and stores it into the named variable. Frame branch writes the new word directly. Global branch resolves the slot and stores via FUN_00569060. Both branches call instance vtable slot +4 with the previous slot word (change-notify or release hook, inferred), then FUN_005dc060(1) clears the temporary slot.
- Evidence: lines 2459-2477.
- Confidence: medium (the vtable+4 call meaning and the global-branch temp handling are inferred).

### 0x81  STORE_VAR_STACK (guess)
- Operands: none. ip advances only past the opcode (instruction length 1).
- Stack: pops 1 value (FUN_005dd030 into fStack_214), then pops 1 int variable ref (FUN_005dcff0) -> none. Top of stack is the value, the int beneath it selects the variable.
- Effect: stack-operand form of 0x80. The variable reference is taken from the popped int instead of an operand: frame offset when the int has bit 15 clear, indirect slot when set. Same store and vtable+4 notify as 0x80.
- Evidence: lines 2478-2495.
- Confidence: medium.

### 0x82  PUSH_VAR (guess)
- Operands: u16 variable ref at ip+1 (FUN_005e6e20(0)). ip += 2 in both arms (instruction length 3). Bit 15 set (high byte sign bit) = indirect slot; clear = frame.
- Stack: none -> 1 value pushed (depth +1).
- Effect: indirect arm: copies the resolved slot onto the operand stack with its tag (FUN_005820d0). It first checks depth against capacity and hits the int3/assert path if full. Frame arm: reads the frame word and pushes it as a tag-4 object handle (FUN_00569060 calls vtable+0x24 on that word, so frame words are treated as object pointers).
- Evidence: lines 2496-2518.
- Confidence: medium. The frame-arm tag-4 interpretation is medium-low.

### 0x83  PUSH_NAMED_LITERAL (guess)
- Operands: NUL-terminated string starting at ip+1 (pbStack_110). ip += strlen+1 (instruction length 1+len+1). The string is read by the strlen trick at lines 2537-2545.
- Stack: none -> 1 value.
- Effect: if the string equals DAT_0069c2fc, pushes int 0. If it equals "float" (s_float_0069c480), pushes float 0.0. Otherwise calls instance vtable slot 0 with (name, 0) to look up an object by name, pushes it as a tag-4 handle (FUN_005dcf10), then releases the lookup reference (vtable+0x28).
- Evidence: lines 2520-2546. Helpers FUN_005dced0, FUN_005dcef0, FUN_005dcf10.
- Confidence: medium. The meaning of DAT_0069c2fc is not known from this text.

### 0x86  TYPED_OP_BY_NAME (guess)
- Operands: NUL-terminated name string at ip+1 (pbStack_110). ip += strlen+1 BEFORE dispatch (instruction length 1+len+1).
- Stack: depends on the top value's tag (see Effect). Pops/pushes listed below.
- Effect: copies the top slot into a scratch slot (FUN_005dd090 + FUN_005820d0), then calls FUN_005dc080 to get a kind code (tag inferred: switch cases 1, 2, 4). Then dispatches on kind and name:
  - kind 1 (number): "Fuzzy" pops int, pushes float 1.0 if nonzero else 0.0. "Float" pops int, pushes float(int). DAT_0069c310 pops int, pushes int 0/1. "stateref" is a no-op. Any other name falls through to the shared block below.
  - kind 1 or 2 (shared block): name DAT_0069c300 or DAT_0069c310 pops a value as float (FUN_005dd010), converts with __ftol, pushes int. Names Fuzzy/SceneRef/ActorRef/SoundRef/SoundSetRef are no-ops. Any other name runs a long object-construction path (FUN_0040c960, FUN_005dd1e0, FUN_005dce50, FUN_005dbee0 with a "_Type" string, vtable slot 0 lookup, vtable+0x14).
  - kind 4 (object): pops the object into scratch, calls FUN_005dd220, then calls the object vtable+0x18 with (name, output buffer), then FUN_005dc060(1).
  - any other kind: int3 / assert path.
- Evidence: lines 2560-2654. The shared-block and kind-4 semantics are only partly resolved.
- Confidence: low. Multi-branch helper behaviour (FUN_005dc080, FUN_005dd090, FUN_005dd220, FUN_005dbee0) was not decompiled; this is a structural reading, not a verified semantics.

### 0x87  SATURATE01 (guess)
- Operands: none (instruction length 1).
- Stack: pops 1 float (FUN_005dd010) -> pushes 1 float.
- Effect: clamps the popped float to [0.0, 1.0] (>= 1.0 becomes 1.0, <= 0.0 becomes 0.0, otherwise unchanged) and pushes the result.
- Evidence: lines 2655-2667 (fStack_208 clamp, FUN_005dcef0 push).
- Confidence: high on logic; medium on FUN_005dd010 as a pop-float helper.

### 0x89, 0x8a, 0x8b, 0x8c  ARITH_ASSIGN_VAR (guess: ADD / SUB / MUL / DIV assign)
- Operands: u16 destination ref at ip+1 (FUN_005e6e20(0)), u16 source ref at ip+3 (FUN_005e6e20(2)). ip += 4 on every successful arm (instruction length 5). Bit 15 of each ref = indirect (FUN_005e79e0), clear = frame offset.
- Stack: none.
- Effect: dest = dest OP src, using int arithmetic. 0x89 add, 0x8a sub, 0x8b mul, 0x8c div. The source value is a frame word or an indirect slot value (iStack_20c). Frame destination writes directly. Indirect destination calls helpers FUN_005dc340 (add; sub uses a negated copy), FUN_005dc4c0 (mul), FUN_005dc4d0 (div). Division by zero goes to FUN_005d7ad0 and then the default path, with no ip advance.
- Quirk: the indirect div arm (0x8c, lines 2734-2737) calls FUN_005e79e0(iStack_20c), resolving the slot with the source VALUE instead of the destination operand (uVar12). This looks like a bug or an unfinished path. Not verified by running it.
- Evidence: lines 2668-2741. Helper names FUN_005dc340/4c0/4d0 are inferred from usage, not decompiled.
- Confidence: medium.

### (not an opcode) default, lines 2547-2559
- Unknown opcode path. Calls FUN_005df570 to get an exception context (this overwrites piVar20, so ip is not preserved here). Raises "Script Exception: Invalid script" through vtable+0x14 with an offset of ip-1 (iVar21-1), then int3 / g_pInt3Handler.
- Confidence: high.



# Opcodes 0x89 .. 0x9D (interp_5D7B20.c lines 2668-2986)

Notes on shared encodings used below:
- `FUN_005e6e20(off)` reads a u16 operand at ip+off (ip = already post-opcode). Low 16 bits = frame offset; bit 15 (0x8000) of the value = indirect/global ref, resolved via `FUN_005e79e0`.
- `FUN_005e6e40()` reads a 4-byte immediate at ip (assumed from its use with `ip += 4`).
- `FUN_005e6e30(off)` reads a packed 4-byte value at ip+off (bits 0-7, 8-15 and bit 17 are used).
- `FUN_0040c960()` pops an int from the operand stack. `FUN_005dcff0()` returns a u16 from a helper stack.
- Every case that does not advance ip has size 1 (ip advanced only by the pre-switch +1).
- Divide-by-zero paths (`LAB_005db844`) call `FUN_005d7ad0(param_1)` (error/abort helper) and then advance ip by 4 (via `switchD_005db708_default`) in the int/float groups.

### 0x89, 0x8A, 0x8B, 0x8C  ADD_I, SUB_I, MUL_I, DIV_I (int, in place on frame variable)
- Operands: two u16 variable refs. Op A (dest) at ip+0, op B (source) at ip+2. ip advanced by 4 more after the reads (total instruction 5 bytes). The opcode selects the operation by `uVar23 - 0x89` (0 add, 1 sub, 2 mul, 3 div).
- Stack: none -> none.
- Effect: direct dest (A without bit 15): `frame[A] = frame[A] OP value(B)` in int arithmetic; DIV by zero goes to the error helper. Indirect dest (A with bit 15): resolves A via `FUN_005e79e0` and calls `FUN_005dc340` (add; sub also uses it after negating the source into `aiStack_1bc`), `FUN_005dc4c0` (mul), `FUN_005dc4d0` (div, after zero check) with a pointer to the source value. The indirect div path re-resolves the value `iStack_20c` instead of dest A, which looks like a decompiler/source quirk.
- Evidence: 2668-2741 (direct arithmetic 2684-2704, indirect 2709-2739, default fallthrough 2741/2811-2813). Helpers: FUN_005e6e20, FUN_005e79e0, FUN_005dc120, FUN_005dc340, FUN_005dc4c0, FUN_005dc4d0, FUN_005d7ad0.
- Confidence: medium (encoding high; indirect helper semantics unclear).

### 0x8D, 0x8E, 0x8F, 0x90  ADD_F, SUB_F, MUL_F, DIV_F (float, in place on frame variable)
- Operands: two u16 variable refs. Dest at ip+0, source at ip+2. ip advanced by 4 more (total 5 bytes). Selector `uVar23 - 0x8d` (0 add, 1 sub, 2 mul, 3 div).
- Stack: none -> none.
- Effect: direct dest: `frame[A] = frame[A] OP float(B)` (float). Divide by float 0.0 goes to the error helper. Indirect dest (bit 15 set): resolves A via `FUN_005e79e0`, then calls `FUN_005dc480` (add, and sub after negating the source into `afStack_1b4`), `FUN_005dc4e0` (mul), `FUN_005dc550` (div) with a pointer to the source float. Same div-resolution oddity as 0x89 group.
- Evidence: 2742-2810 (direct 2758-2779, indirect 2782-2809), fallthrough 2811-2813. Helpers: FUN_005e6e20, FUN_005e79e0, FUN_005dc480, FUN_005dc4e0, FUN_005dc550, FUN_005d7ad0.
- Confidence: medium.

### 0x91  ADJ_STACKPTR_IMM (adjusts the u16 at struct +0x98 = `param_1+0x26`)
- Operands: s32 immediate at ip (read by `FUN_005e6e40`). ip += 4 in both branches (total 5 bytes).
- Stack: pops one int via `FUN_0040c960`-family calls in the positive branch; no net push visible. Uncertain.
- Effect: if imm < 0: computes `cur + imm` into a helper, calls `FUN_005dd130`, then stores `FUN_005dcff0()` into the u16 at +0x98. If imm >= 0: pushes the current u16 at +0x98 onto a helper stack (`FUN_005dced0`), then sets +0x98 from `FUN_0040c960()`. Looks like a scope/stack-pointer adjust, but exact meaning unclear.
- Evidence: 2814-2831 (negative branch 2816-2823, positive 2824-2830). Helpers: FUN_005e6e40, FUN_005dd130, FUN_005dcff0, FUN_005dced0, FUN_0040c960.
- Confidence: low (operand and ip exact; semantics of the u16 at +0x98 unknown).

### 0x92  UNKNOWN_FUNC_E7630 (no operands)
- Operands: none. ip advanced by 1 only (size 1).
- Stack: unknown (helper not decompiled in my range).
- Effect: calls `FUN_005e7630()` and continues. No visible state change in this function.
- Evidence: 2832-2834.
- Confidence: low.

### 0x93  WAIT_OR_YIELD (budget / scheduler)
- Operands: none. ip advanced by 1 only (size 1). Note: this case reassigns the local `piVar20` (ip pointer) to `FUN_005dc120()`; the loop must re-derive it at the next instruction.
- Stack: pops/reads one value (`FUN_005dd030(&fStack_214)` then peek via `FUN_005dc120()`).
- Effect: if the peeked int is < 1, sets the per-tick budget `uStack_108 = 1000000` (effectively ends this tick, i.e. yields). Otherwise calls `FUN_005dd960` with the u16 at the peeked pointer (timed wait?).
- Evidence: 2835-2845. Helpers: FUN_005dd030, FUN_005dc120, FUN_005dd960.
- Confidence: low (budget semantics and the FUN_005dd960 branch unclear).

### 0x94  SET_BUDGET_IMM
- Operands: s32 immediate at ip (`FUN_005e6e40`). ip += 4 (total 5 bytes).
- Stack: none -> none.
- Effect: `uStack_108 = imm`, i.e. sets the per-tick instruction budget variable to the immediate.
- Evidence: 2846-2849.
- Confidence: medium (encoding high; the budget meaning comes from the brief).

### 0x96  CALL_NAMED_DISPATCH (name-based call with argument stack; flag bit 17)
- Operands: u16 ref at ip+0 (name/handle, resolved through `FUN_005e9390`), u16 ref at ip+2 (name, resolved through `FUN_005e9390`), u16 at ip+4 (`uStack_100`), packed 4-byte value at ip+6 (`uVar23`: low byte and bits 8-15 = two argument counts; bit 17 = dispatch flag). ip += 10 (total 11 bytes).
- Stack: pops several ints (`FUN_0040c960` for the return value, `FUN_0040c970`, completion check `FUN_005dd3f0`), reserves/reshapes argument slots with `FUN_005dd1e0` (count from byte 7). Net effect not fully determined.
- Effect: `__strcmpi` of the second name against the literal "stackidx" is called but its result is discarded. If bit 17 is clear: `FUN_005dd090(0)`, `FUN_005dc110`, `FUN_005dcfc0` produce the target. If bit 17 is set: target = `(*param_1)[0](name)`, a virtual call through the instance vtable. Then it calls vtable slot +0x14 on the target with a result buffer, reads the result, and releases/ calls via vtable (+0x28 when budget is 0, else instance slot +4). If the completion check `FUN_005dd3f0()` returns 0 and the popped value is nonzero, sets `cStack_1fd = 1`, `uStack_108 = 0`, `iStack_104 = 0` (suspend for this tick).
- Evidence: 2850-2900. Helpers: FUN_005e6e20, FUN_005e6e30, FUN_005e9390, FUN_005dd090, FUN_005dc110, FUN_005dcfc0, FUN_005dbee0, FUN_005dd3f0.
- Confidence: low (the call protocol and the stack shape are not fully worked out; the strcmpi result is unused in the decompile).

### 0x97  CALL_OBJ_METHOD (method call on an object handle)
- Operands: u16 ref at ip+0 (object handle variable; bit 15 selects indirect via `FUN_005e79e0`/`FUN_005dc120`), u16 at ip+2 (name via `FUN_005e9390`), u16 at ip+4 (`uStack_100`), packed 4-byte value at ip+6 (two byte counts, same as 0x96; bit 17 is ignored here). ip += 10 (total 11 bytes).
- Stack: pops several ints (`FUN_0040c960`, `FUN_0040c970`), argument slots reshaped via `FUN_005dd1e0`. No net push visible.
- Effect: the object handle (first operand) is loaded into `pbStack_110`; the method name comes from operand 2; the call is `(*(object)+0x14)(result buffer)` (vtable slot 5). The result is popped into `afStack_16c` and assigned via `FUN_005dd130`. Same completion check and suspend tail as 0x96 (`cStack_1fd = 1`, `uStack_108 = 0`, `iStack_104 = 0`).
- Evidence: 2901-2939. Helpers: FUN_005e6e20, FUN_005e6e30, FUN_005e79e0, FUN_005dc120, FUN_005e9390, FUN_005dbee0, FUN_005dd130, FUN_005dd3f0.
- Confidence: low.

### 0x98  PUSH_VAR_REF (pushes a resolved variable reference onto a helper stack)
- Operands: u16 ref at ip+0. ip += 2 (total 3 bytes).
- Stack: no operand-stack change; pushes one entry onto the helper stack via `FUN_005dceb0`.
- Effect: resolves the u16 through `FUN_005e78e0` (a different resolver than `FUN_005e79e0`), pushes it with `FUN_005dceb0`, and increments `uStack_108` (budget/counter, meaning unclear).
- Evidence: 2940-2946.
- Confidence: low.

### 0x99  LOAD_VAR_FROM_REF (pops a u16 reference, pushes its value)
- Operands: none. ip not advanced beyond the pre-switch +1 (size 1).
- Stack: pops one u16 reference via `FUN_005dcff0()`; pushes one 4-byte value via `FUN_005dcf10` (the value of that variable, read from the frame or, for bit-15 refs, through `FUN_005e79e0` + `FUN_005dc120`).
- Effect: dereference; pairs with 0x98 (push ref / load through ref).
- Evidence: 2947-2957.
- Confidence: low.

### 0x9A  UNKNOWN_FUNC_E7900 (no operands)
- Operands: none. Size 1.
- Stack: unknown.
- Effect: calls `FUN_005e7900()` and continues. Nothing else visible here.
- Evidence: 2958-2960.
- Confidence: low.

### 0x9B  UNKNOWN_FUNC_E7960 (no operands)
- Operands: none. Size 1.
- Stack: unknown.
- Effect: calls `FUN_005e7960()` and continues. Nothing else visible here.
- Evidence: 2961-2963.
- Confidence: low.

### 0x9C  FLAG_SET_IF_CLEAR
- Operands: none. Size 1.
- Stack: none.
- Effect: if `FUN_005dd3f0()` returns 0, calls `FUN_005dd420(1)` (sets a flag to 1).
- Evidence: 2964-2969.
- Confidence: low.

### 0x9D  FLAG_CLEAR_IF_SET_AND_RESUME
- Operands: none. Size 1.
- Stack: pops one int (`FUN_0040c960`) only when the flag was set.
- Effect: if `FUN_005dd400()` is nonzero, calls `FUN_005dd420(0)` (clears the flag), pops a value, and if nonzero sets `cStack_1fd = 1`, `uStack_108 = 0`, `iStack_104 = 0` (suspend). Pairs with 0x9C and the completion check used in 0x96/0x97.
- Evidence: 2970-2981.
- Confidence: low.

Not in my range but relevant: there is no `case 0x95`; it falls to the post-switch `FUN_005d7ad0(param_1)` at line 2983 (error/default path).

