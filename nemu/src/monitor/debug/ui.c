#include "monitor/monitor.h"
#include "monitor/expr.h"
#include "monitor/watchpoint.h"
#include "nemu.h"
#include<string.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>

void cpu_exec(uint64_t);

/* We use the `readline' library to provide more flexibility to read from stdin. */
char* rl_gets() {
  static char *line_read = NULL;

  if (line_read) {
    free(line_read);
    line_read = NULL;
  }

  line_read = readline("(nemu) ");

  if (line_read && *line_read) {
    add_history(line_read);
  }

  return line_read;
}

static int cmd_c(char *args) {
  cpu_exec(-1);
  return 0;
}

static int cmd_q(char *args) {
  return -1;
}

static int cmd_help(char *args);
static int cmd_si(char *args);
static int cmd_info(char *args);
static int cmd_x(char *args);
static int cmd_p(char *args);
static int cmd_w(char *args);
static int cmd_d(char *args);
static struct {
  char *name;
  char *description;
  int (*handler) (char *);
} cmd_table [] = {
  { "help", "Display informations about all supported commands", cmd_help },
  { "c", "Continue the execution of the program", cmd_c },
  { "q", "Exit NEMU", cmd_q },
  {"si","Execute N instructions, the default number is 1", cmd_si},
  {"info", "print the state of reg/watchpoint", cmd_info},
  {"x", "scan the memory", cmd_x},
  {"p", "calculate the value of the expr", cmd_p},
  {"w", "set watchpoint", cmd_w},
  {"d", "delete watchpoint", cmd_d}
  /* TODO: Add more commands */

};

#define NR_CMD (sizeof(cmd_table) / sizeof(cmd_table[0]))

static int cmd_help(char *args) {
  /* extract the first argument */
  char *arg = strtok(NULL, " ");
  int i;

  if (arg == NULL) {
    /* no argument given */
    for (i = 0; i < NR_CMD; i ++) {
      printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
    }
  }
  else {
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(arg, cmd_table[i].name) == 0) {
        printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
        return 0;
      }
    }
    printf("Unknown command '%s'\n", arg);
  }
  return 0;
}

static int cmd_si(char *args){
  //没有参数，则默认执行一次
  if(args == NULL){
      cpu_exec(1);
      return 0;
  }
  int n;
  if(sscanf(args, "%d", &n) == EOF){//输入无整数
      printf("Error:please input a number");
  }
  else {
      cpu_exec(n);
  }
  return 0;
}

static int cmd_info(char *args){
  char *arg = strtok(NULL, " ");
  static const char *gpr32[] = {"eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"};
  static const char *gpr16[] = {"ax",  "cx",  "dx",  "bx",  "sp",  "bp",  "si",  "di"};
  static const char *gpr8[] = {"al",  "cl",  "dl",  "bl",  "ah",  "ch",  "dh",  "bh"};
  if(arg == NULL || arg[0] == 'r'){
      for (int i = 0; i < 4; i++) {
        printf("| %-4s %010x | %-3s %010x | %-3s %010x|\n",
               gpr32[i], cpu.gpr[i]._32,
               gpr16[i], cpu.gpr[i]._16,
               gpr8[i], cpu.gpr[i]._8[0]);
       }

    // 后4个寄存器（esp/ebp/esi/edi）
        for (int i = 4; i < 8; i++) {
          printf("| %-4s %010x | %-3s %010x | %-3s %010x|\n",
               gpr32[i], cpu.gpr[i]._32,
               gpr16[i], cpu.gpr[i]._16,
               gpr8[i], cpu.gpr[i]._8[1]);
        }

    // pc(eip)
        printf("pc  %010x\n", cpu.eip);
  }
  else if(arg[0] == 'w'){
  //监视点，待写
	print_wp();
  }
  else{
	printf("输入的info参数有误：'%c'\n",arg[0]);
  }
  return 0;
}



static int cmd_x(char *args){
  char *N = strtok(args, " ");
  char *expr = N + strlen(N) + 1;
  int scan_num = 0;
  for(int i = 0;i<strlen(N);i++){
      int number1 = (N[i] - '0');
      for(int j = strlen(N)-i-1;j>0;j--){
          number1 *= 10;
      }
      scan_num += number1;
  }
  printf("%d",scan_num);
  int length = strlen(expr)-2;
  int expr_val = 0;
  for(int i = 2;i<strlen(expr);i++){
      int number2 = (expr[i] - '0');
      for(int j = length-i+1;j>0;j--){
          number2 *= 16;
      }
      expr_val += number2;
  }
  printf("calculate result:");
  for(int i = 0; i<8-length ;i++){
      printf("%c", '0');
  } 
  printf("%s,    %d\n", expr+2, expr_val);
  for(int i = 0; i < scan_num; i++){
      uint32_t val = vaddr_read(expr_val + (i << 2), 4);
      printf("%08x ", val);
  } 
  printf("\n");
  return 0;
}

static int cmd_p(char *args){
  if(args == NULL) { 
	puts("Command format: \"p EXPR\"");
	return 0;
  }

  bool success;
  uint32_t val = expr(args, &success);
  if(!success) {
	printf("invalid expression: '%s'\n", args);
  } else {
	printf("%d\n", val);
  }
  return 0;
}

static int cmd_w(char *args){
  if(args == NULL){
	printf("请输入表达式\n");
	return 0;
  }
  args += strspn(args," ");
  int NO = set_wp(args);
  if(NO == -1){
	printf("表达式非法\n");
  }
  printf("已成功设置监视点\n");
  return 0;
}

static int cmd_d(char *args){
  char *p = strtok(NULL, " ");
  if(p == NULL) {
	char c;
	while(1) {
		printf("是否要删除所有监视点 (y or n)");
		c = getchar();
		
		switch(c) {
			case 'y': 
				delete_all_wp();
				return 0;
			case 'n': return 0;
			default: puts("Please answer y or n.");
		}
	}
  }	
  int NO;
  for(; p != NULL; p = strtok(NULL, " ")) {
	if(sscanf(p, "%d", &NO) != 1) {
		printf("输入的监视点序号有误: '%s'\n", p);
		return 0;
	}
	delete_wp(NO);
  }
  return 0;
}

void ui_mainloop(int is_batch_mode) {
  if (is_batch_mode) {
    cmd_c(NULL);
    return;
  }

  while (1) {
    char *str = rl_gets();
    char *str_end = str + strlen(str);

    /* extract the first token as the command */
    char *cmd = strtok(str, " ");
    if (cmd == NULL) { continue; }

    /* treat the remaining string as the arguments,
     * which may need further parsing
     */
    char *args = cmd + strlen(cmd) + 1;
    if (args >= str_end) {
      args = NULL;
    }

#ifdef HAS_IOE
    extern void sdl_clear_event_queue(void);
    sdl_clear_event_queue();
#endif

    int i;
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(cmd, cmd_table[i].name) == 0) {
        if (cmd_table[i].handler(args) < 0) { return; }
        break;
      }
    }

    if (i == NR_CMD) { printf("Unknown command '%s'\n", cmd); }
  }
}
