#include "cpu/exec.h"

make_EHelper(test) {
  //TODO();
  rtl_and(&t2,&id_dest->val,&id_src->val);
  rtl_update_ZFSF(&t2, id_dest->width);
  rtl_set_CF(&tzero);
  rtl_set_OF(&tzero);
  print_asm_template2(test);
}

make_EHelper(and) {
  //TODO();
  rtl_and(&t2,&id_dest->val,&id_src->val);
  //标志寄存器赋值
  rtl_update_ZFSF(&t2, id_dest->width);
  rtl_set_CF(&tzero);//只能用零寄存器来
  rtl_set_OF(&tzero);
  operand_write(id_dest, &t2);
  print_asm_template2(and);
}

make_EHelper(xor) {
  //TODO();
  rtl_xor(&t2,&id_dest->val,&id_src->val);
  //标志寄存器赋值
  rtl_update_ZFSF(&t2, id_dest->width);
  rtl_set_CF(&tzero);//只能用零寄存器来
  rtl_set_OF(&tzero);
  operand_write(id_dest, &t2);
  print_asm_template2(xor);
}

make_EHelper(or) {
  //TODO();
  rtl_or(&t2,&id_dest->val,&id_src->val);
  //标志寄存器赋值
  rtl_update_ZFSF(&t2, id_dest->width);
  rtl_set_CF(&tzero);//只能用零寄存器来
  rtl_set_OF(&tzero);
  operand_write(id_dest, &t2);
  print_asm_template2(or);
}

make_EHelper(sar) {
  //TODO();

  rtl_sar(&t0, &id_dest->val, &id_src->val);


  rtl_update_ZFSF(&t0, id_dest->width);
  if (id_src->val > 0) {
    // 计算要移动的位数
    rtlreg_t shift = id_src->val - 1;

    // 右移把最后要移出的位放到最低位
    rtl_shr(&t1, &id_dest->val, &shift);

    // 取出最低位
    t2 = t1 & 1;


    rtl_set_CF(&t2);
  } else {
    rtl_set_CF(&tzero);
  }


  rtl_set_OF(&tzero);

  // 写回结果
  operand_write(id_dest, &t0);
  print_asm_template2(sar);
}

make_EHelper(shl) {
  //TODO();
  // unnecessary to update CF and OF in NEMU
  rtl_shl(&t2, &id_dest->val, &id_src->val);
  operand_write(id_dest, &t2);
  rtl_update_ZFSF(&t2, id_dest->width);
  print_asm_template2(shl);
}

make_EHelper(shr) {
  //TODO();
  // unnecessary to update CF and OF in NEMU
  rtl_shr(&t2, &id_dest->val, &id_src->val);

  operand_write(id_dest, &t2);

  rtl_update_ZFSF(&t2, id_dest->width);

  print_asm_template2(shr);
}

make_EHelper(setcc) {
  uint8_t subcode = decoding.opcode & 0xf;
  rtl_setcc(&t2, subcode);
  operand_write(id_dest, &t2);

  print_asm("set%s %s", get_cc_name(subcode), id_dest->str);
}

make_EHelper(not) {
  //TODO();
  
  rtl_not(&id_dest->val);
  operand_write(id_dest, &id_dest->val);
  print_asm_template1(not);
}
