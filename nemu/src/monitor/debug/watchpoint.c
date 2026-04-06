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

void free_wp(WP *wp){//要不要考率wp为NULL
  assert(wp != NULL);
  for(int i = 0;i<sizeof(wp->expression);i++){
	wp->expression[i] = '\0';
  }
  wp->val = 0;
  WP * tmp = head;
  WP * ptmp = NULL;
  while(tmp != NULL){//找wp的在head里的前驱
	if(tmp == wp)break;
	ptmp = tmp;
	tmp = tmp->next;
  }
  if(tmp != wp){
	printf("这个监视点并未使用");
	return;
  }
  ptmp -> next = tmp->next;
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
  free(tmp);
  return 0;
}








