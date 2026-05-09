#include "cpu/exec.h"

make_EHelper(add) {
  // 1. 先把结果算出来，存在 t0 里（后面要用）
  rtl_add(&t0, &id_dest->val, &id_src->val);
  
  // 2. 更新 ZF 和 SF
  rtl_update_ZFSF(&t0, id_dest->width);
  
  // 3. 计算 CF：结果(t0) < 被加数(id_dest->val) → 有进位
  rtl_sltu(&t1, &t0, &id_dest->val);
  rtl_set_CF(&t1);
  
  // 4. 计算 OF：两个正数相加变负 OR 两个负数相加变正
  // 符号位：被加数(dest) ^ 结果(t0)
  rtl_xor(&t1, &id_dest->val, &t0);
  // 符号位：加数(src) ^ 结果(t0)
  rtl_xor(&t2, &id_src->val, &t0);
  // 同时满足 → 溢出
  rtl_and(&t1, &t1, &t2);
  // 取最高位
  rtl_msb(&t1, &t1, id_dest->width);
  rtl_set_OF(&t1);
  
  // 5. 把结果(t0)写回目的操作数
  operand_write(id_dest, &t0);
  
  print_asm_template2(add);
}

make_EHelper(sub) {
  //TODO();
  rtl_sub(&t2, &id_dest->val, &id_src->val);//将目标操作数与源操作数的差存在t2寄存器
  //  更新 ZF(零标志) 和 SF(符号标志)
  // 根据减法结果 t2 更新 零标志ZF 和 符号标志SF
  // ZF = (t2 == 0) ? 1 : 0
  // SF = 最高位（结果正负）
  rtl_update_ZFSF(&t2, id_dest->width);
  //更新cf
  // rtl_sltu：无符号比较，判断 a < b ?
  // 减法借位规则：当 被减数 < 结果 时，说明发生借位
  rtl_sltu(&t0, &id_dest->val, &t2);  // t0 = (被减数 < 结果) ? 1 : 0
  rtl_set_CF(&t0);                   // 将 t0 的值写入 CF 标志位

  // OF 
  // 被减数与减数符号不同，且被减数与结果符号不同 → 溢出
  rtl_xor(&t0, &id_dest->val, &id_src->val);  // t0 = 被减数符号 ^ 减数符号（判断符号是否不同）
  rtl_xor(&t1, &id_dest->val, &t2);           // t1 = 被减数符号 ^ 结果符号（判断符号是否不同）
  
  rtl_and(&t0, &t0, &t1);         // t0 = t0 & t1，同时满足才会溢出
  rtl_msb(&t0, &t0, id_dest->width); // 取出最高位（真正的溢出判断结果）
  rtl_set_OF(&t0);                // 将值写入 OF 标志位

  // 将减法新结果 t2 写回到 dest
  operand_write(id_dest, &t2);
  print_asm_template2(sub);
}

make_EHelper(cmp) {
  //TODO();
  // CMP 就是 SUB 但不写回结果
  rtl_sub(&t0, &id_dest->val, &id_src->val);

  rtl_update_ZFSF(&t0, id_dest->width);

  rtl_sltu(&t1, &id_dest->val, &id_src->val);
  rtl_set_CF(&t1);

  rtl_xor(&t1, &id_dest->val, &id_src->val);
  rtl_xor(&t2, &id_dest->val, &t0);
  rtl_and(&t1, &t1, &t2);
  rtl_msb(&t1, &t1, id_dest->width);
  rtl_set_OF(&t1);

  print_asm_template2(cmp);
}

make_EHelper(inc) {
  //TODO();
  t0 = 1;//要加的
  rtl_add(&t2, &id_dest->val, &t0);
  operand_write(id_dest, &t2);
 
  rtl_update_ZFSF(&t2, id_dest->width);
//of
// 1. t0 = 原值 异或 1（因为 inc 是 +1，源操作数固定是 1）,id_dest->val还是原值
rtl_xor(&t0, &id_dest->val, &id_src->val);

// 2. t0 = ~t0 （按位取反）
rtl_not(&t0);
//前两句判断原值和1的符号是否相同
// 3. t1 = 原值 异或 新值（结果）
rtl_xor(&t1, &id_dest->val, &t2);

// 4. t0 = t0 & t1
rtl_and(&t0, &t0, &t1);

// 5. 取出最高位（符号位）
rtl_msb(&t0, &t0, id_dest->width);

// 6. 设置 OF
rtl_set_OF(&t0);
  print_asm_template1(inc);
}

make_EHelper(dec) {
  //TODO();
  t0 = 1;//要减去的
  rtl_sub(&t1, &id_dest->val, &t0);
  operand_write(id_dest, &t1);
 
  rtl_update_ZFSF(&t1, id_dest->width);
//of
  rtl_xor(&t0, &id_dest->val, &id_src->val);
  rtl_xor(&t2, &id_dest->val, &t1);
  rtl_and(&t0, &t0, &t2);
  rtl_msb(&t0, &t0, id_dest->width);
  rtl_set_OF(&t0);
  print_asm_template1(dec);
}

make_EHelper(neg) {
  TODO();

  print_asm_template1(neg);
}

make_EHelper(adc) {
  rtl_add(&t2, &id_dest->val, &id_src->val);
  rtl_sltu(&t3, &t2, &id_dest->val);
  rtl_get_CF(&t1);
  rtl_add(&t2, &t2, &t1);
  operand_write(id_dest, &t2);

  rtl_update_ZFSF(&t2, id_dest->width);

  rtl_sltu(&t0, &t2, &id_dest->val);
  rtl_or(&t0, &t3, &t0);
  rtl_set_CF(&t0);

  rtl_xor(&t0, &id_dest->val, &id_src->val);
  rtl_not(&t0);
  rtl_xor(&t1, &id_dest->val, &t2);
  rtl_and(&t0, &t0, &t1);
  rtl_msb(&t0, &t0, id_dest->width);
  rtl_set_OF(&t0);

  print_asm_template2(adc);
}

make_EHelper(sbb) {
  rtl_sub(&t2, &id_dest->val, &id_src->val);
  rtl_sltu(&t3, &id_dest->val, &t2);
  rtl_get_CF(&t1);
  rtl_sub(&t2, &t2, &t1);
  operand_write(id_dest, &t2);

  rtl_update_ZFSF(&t2, id_dest->width);

  rtl_sltu(&t0, &id_dest->val, &t2);
  rtl_or(&t0, &t3, &t0);
  rtl_set_CF(&t0);

  rtl_xor(&t0, &id_dest->val, &id_src->val);
  rtl_xor(&t1, &id_dest->val, &t2);
  rtl_and(&t0, &t0, &t1);
  rtl_msb(&t0, &t0, id_dest->width);
  rtl_set_OF(&t0);

  print_asm_template2(sbb);
}

make_EHelper(mul) {
  rtl_lr(&t0, R_EAX, id_dest->width);
  rtl_mul(&t0, &t1, &id_dest->val, &t0);

  switch (id_dest->width) {
    case 1:
      rtl_sr_w(R_AX, &t1);
      break;
    case 2:
      rtl_sr_w(R_AX, &t1);
      rtl_shri(&t1, &t1, 16);
      rtl_sr_w(R_DX, &t1);
      break;
    case 4:
      rtl_sr_l(R_EDX, &t0);
      rtl_sr_l(R_EAX, &t1);
      break;
    default: assert(0);
  }

  print_asm_template1(mul);
}

// imul with one operand
make_EHelper(imul1) {
  rtl_lr(&t0, R_EAX, id_dest->width);
  rtl_imul(&t0, &t1, &id_dest->val, &t0);

  switch (id_dest->width) {
    case 1:
      rtl_sr_w(R_AX, &t1);
      break;
    case 2:
      rtl_sr_w(R_AX, &t1);
      rtl_shri(&t1, &t1, 16);
      rtl_sr_w(R_DX, &t1);
      break;
    case 4:
      rtl_sr_l(R_EDX, &t0);
      rtl_sr_l(R_EAX, &t1);
      break;
    default: assert(0);
  }

  print_asm_template1(imul);
}

// imul with two operands
make_EHelper(imul2) {
  rtl_sext(&id_src->val, &id_src->val, id_src->width);
  rtl_sext(&id_dest->val, &id_dest->val, id_dest->width);

  rtl_imul(&t0, &t1, &id_dest->val, &id_src->val);
  operand_write(id_dest, &t1);

  print_asm_template2(imul);
}

// imul with three operands
make_EHelper(imul3) {
  rtl_sext(&id_src->val, &id_src->val, id_src->width);
  rtl_sext(&id_src2->val, &id_src2->val, id_src->width);
  rtl_sext(&id_dest->val, &id_dest->val, id_dest->width);

  rtl_imul(&t0, &t1, &id_src2->val, &id_src->val);
  operand_write(id_dest, &t1);

  print_asm_template3(imul);
}

make_EHelper(div) {
  switch (id_dest->width) {
    case 1:
      rtl_li(&t1, 0);
      rtl_lr_w(&t0, R_AX);
      break;
    case 2:
      rtl_lr_w(&t0, R_AX);
      rtl_lr_w(&t1, R_DX);
      rtl_shli(&t1, &t1, 16);
      rtl_or(&t0, &t0, &t1);
      rtl_li(&t1, 0);
      break;
    case 4:
      rtl_lr_l(&t0, R_EAX);
      rtl_lr_l(&t1, R_EDX);
      break;
    default: assert(0);
  }

  rtl_div(&t2, &t3, &t1, &t0, &id_dest->val);

  rtl_sr(R_EAX, id_dest->width, &t2);
  if (id_dest->width == 1) {
    rtl_sr_b(R_AH, &t3);
  }
  else {
    rtl_sr(R_EDX, id_dest->width, &t3);
  }

  print_asm_template1(div);
}

make_EHelper(idiv) {
  rtl_sext(&id_dest->val, &id_dest->val, id_dest->width);

  switch (id_dest->width) {
    case 1:
      rtl_lr_w(&t0, R_AX);
      rtl_sext(&t0, &t0, 2);
      rtl_msb(&t1, &t0, 4);
      rtl_sub(&t1, &tzero, &t1);
      break;
    case 2:
      rtl_lr_w(&t0, R_AX);
      rtl_lr_w(&t1, R_DX);
      rtl_shli(&t1, &t1, 16);
      rtl_or(&t0, &t0, &t1);
      rtl_msb(&t1, &t0, 4);
      rtl_sub(&t1, &tzero, &t1);
      break;
    case 4:
      rtl_lr_l(&t0, R_EAX);
      rtl_lr_l(&t1, R_EDX);
      break;
    default: assert(0);
  }

  rtl_idiv(&t2, &t3, &t1, &t0, &id_dest->val);

  rtl_sr(R_EAX, id_dest->width, &t2);
  if (id_dest->width == 1) {
    rtl_sr_b(R_AH, &t3);
  }
  else {
    rtl_sr(R_EDX, id_dest->width, &t3);
  }

  print_asm_template1(idiv);
}
