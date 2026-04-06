#ifndef __WATCHPOINT_H__
#define __WATCHPOINT_H__

#include "common.h"

typedef struct watchpoint {
  int NO;
  struct watchpoint *next;
  char expression[64];//表达式
  uint32_t val;//结果

  /* TODO: Add more members if necessary */


} WP;
int set_wp(char*e);
bool delete_wp(int NO);
void delete_all_wp();
void print_wp();
WP* get_head();
#endif
