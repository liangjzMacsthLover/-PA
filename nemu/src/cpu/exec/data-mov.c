#include "cpu/exec.h"

make_EHelper(mov) {
  operand_write(id_dest, &id_src->val);
  print_asm_template2(mov);
}

make_EHelper(push) {
  //TODO();
  if (id_dest->width == 1) {//取id_dest即目标寄存器，是立即数，进行符号拓展
	id_dest->val = (int32_t)(int8_t)id_dest->val;
  }
  rtl_push(&id_dest->val);
  print_asm_template1(push);
}

make_EHelper(pop) {
  //TODO();
  rtl_pop(&t0);//弹出栈顶
  operand_write(id_dest, &t0);//把栈顶数据传到id_dest
  print_asm_template1(pop);
}

make_EHelper(pusha) {
  TODO();

  print_asm("pusha");
}

make_EHelper(popa) {
  TODO();

  print_asm("popa");
}

make_EHelper(leave) {
  //TODO();
  rtl_mv(&cpu.esp, &cpu.ebp);
  rtl_pop(&cpu.ebp);
  print_asm("leave");
}

make_EHelper(cltd) {
  if (decoding.is_operand_size_16) {//16wei
    //TODO();
    rtl_lr(&t0, R_AX, 2);//读eax
    if ((int32_t)(int16_t)(uint16_t)t0 < 0) {//负数
		rtl_addi(&t1, &tzero, 0xffff);
		rtl_sr(R_DX, 2, &t1);
    }
    else {//正数
		rtl_sr(R_DX, 2, &tzero);
    }
  }
  else {
    //TODO();
    rtl_lr(&t0, R_EAX, 4);
    if ((int32_t)t0 < 0) {
		rtl_addi(&t1, &tzero, 0xffffffff);
		rtl_sr(R_EDX, 4, &t1);
    }
    else {
		rtl_sr(R_EDX, 4, &tzero);
    }
  }

  print_asm(decoding.is_operand_size_16 ? "cwtl" : "cltd");
}

make_EHelper(cwtl) {
  if (decoding.is_operand_size_16) {
    TODO();
  }
  else {
    TODO();
  }

  print_asm(decoding.is_operand_size_16 ? "cbtw" : "cwtl");
}

make_EHelper(movsx) {
  id_dest->width = decoding.is_operand_size_16 ? 2 : 4;
  rtl_sext(&t2, &id_src->val, id_src->width);
  operand_write(id_dest, &t2);
  print_asm_template2(movsx);
}

make_EHelper(movzx) {
  id_dest->width = decoding.is_operand_size_16 ? 2 : 4;
  operand_write(id_dest, &id_src->val);
  print_asm_template2(movzx);
}

make_EHelper(lea) {
  rtl_li(&t2, id_src->addr);
  operand_write(id_dest, &t2);
  print_asm_template2(lea);
}


