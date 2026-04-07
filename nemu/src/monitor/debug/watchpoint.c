#include "monitor/watchpoint.h"
#include "monitor/expr.h"
#include<string.h>
#include<stdlib.h>
#define NR_WP 32

static WP wp_pool[NR_WP];
static WP *head, *free_;

void init_wp_pool() {
  int i;
  for (i = 0; i < NR_WP; i ++) {
    wp_pool[i].NO = i;
    wp_pool[i].next = &wp_pool[i + 1];
  }
  wp_pool[NR_WP - 1].next = NULL;

  head = NULL;
  free_ = wp_pool;
}

/* TODO: Implement the functionality of watchpoint */

WP* new_wp(){
  assert(free_ != NULL);
  WP* p = free_;
  free_ = free_->next;
  return p;
}

void free_wp(WP *wp){//要不要考率wp为NULL or 超出
  for(int i = 0;i<sizeof(wp->expression);i++){
	wp->expression[i] = '\0';
  }
  wp->val = 0;
  wp->next = free_;
  free_ = wp;
  return;
}

int set_wp(char *e){
  WP *p = new_wp();
  bool success;
  uint32_t val = expr(e, &success);
  if(!success) return -1;
  p->val = val;
  char*tmp = e;
  strcpy(p->expression, tmp);
  p->next = head;
  head = p;
  return p->NO;
}

bool delete_wp(int  NO){
  WP *p, *pp = NULL;
  for(p = head;p != NULL; p = p->next){
	if(p->NO == NO)break;
	pp = p;
  }
  if(p == NULL)return false;
  else if(pp == NULL)head = p->next;
  else pp->next = p->next;
  free_wp(p);
  return true;
}

void delete_all_wp(){//需要测试
  WP* p,*np;
  for(p = head; p!=NULL;p = np){
	np = p->next;
	free_wp(p);
  }
  head = NULL;
}

void print_wp(){
  printf("Num        Expr        Value\n");
  WP* tmp = head;
  for(;tmp!=NULL;tmp = tmp->next){
	printf("%d        %s        0x%08x\n", tmp->NO, tmp->expression, tmp->val);
  }
  return;
}

WP* get_head(){//为了在cpu_exec里用
  return head;
}




