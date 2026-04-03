#include "nemu.h"

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <sys/types.h>
#include <regex.h>
#include <stdlib.h>

uint32_t eval(uint32_t p, uint32_t q, bool *success);
bool check_parentheses(uint32_t p, uint32_t q, bool *success);
enum {
  TK_NOTYPE = 256, TK_EQ, TK_REGISTER, TK_NUMBER,TK_NUMBER_HEX, TK_NOTEQ, TK_AND, TK_OR

  /* TODO: Add more token types */

};
enum {
OP_LV0 = 0 , // number,register
OP_LV1 = 10 , // ( )
 OP_LV2_1 = 21 ,// unary+,−
OP_LV2_2 = 22 ,// deference *
OP_LV3 = 30 , // * , / , %
OP_LV4 = 40 , // + , −
OP_LV7 = 70 , // == , !=
OP_LV11 = 110 , // &&
OP_LV12 = 120 , // ||
};
static struct rule {
  char *regex;
  int token_type;
} rules[] = {

  /* TODO: Add more rules.
   * Pay attention to the precedence level of different rules.
   */

  {" +", TK_NOTYPE},    // spaces
  {"\\+", '+'},         // plus
  {"\\-",      '-'},
  {"\\*",      '*'},
  {"/",        '/'},
  {"\\(",      '('},
  {"\\)",      ')'},
  {"\\$[a-zA-Z0-9]+", TK_REGISTER},
  {"0[xX][0-9a-fA-F]+", TK_NUMBER_HEX},
  {"0|[1-9][0-9]*", TK_NUMBER},
  {"!=",       TK_NOTEQ},
  {"&&",       TK_AND},
  {"\\|\\|",   TK_OR},
  {"==",       TK_EQ},
};

#define NR_REGEX (sizeof(rules) / sizeof(rules[0]) )

static regex_t re[NR_REGEX];

/* Rules are used for many times.
 * Therefore we compile them only once before any usage.
 */
void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i ++) {
    ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

typedef struct token {
  int type;
  char str[32];
  int precedence;//token优先级
} Token;

Token tokens[32];
int nr_token;

static bool make_token(char *e) {
  int position = 0;
  int i;
  regmatch_t pmatch;

  nr_token = 0;

  while (e[position] != '\0') {
    /* Try all rules one by one. */
    for (i = 0; i < NR_REGEX; i ++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;

        Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
            i, rules[i].regex, position, substr_len, substr_len, substr_start);
        position += substr_len;

        /* TODO: Now a new token is recognized with rules[i]. Add codes
         * to record the token in the array `tokens'. For certain types
         * of tokens, some extra actions should be performed.
         */

        switch (rules[i].token_type) {
          case '+' :
          case '-' :
		tokens[nr_token].type=rules[i].token_type;
		tokens[nr_token].precedence = OP_LV4 ;
		++nr_token;
		break;
          case '*' :
          case '/' :
		tokens[nr_token].type = rules[i].token_type;
		tokens[nr_token].precedence = OP_LV3;
		++nr_token;
		break;
          case '(':
	  case ')':
		tokens[nr_token].type = rules[i].token_type;
		tokens[nr_token].precedence = OP_LV1;
		++nr_token;
		break;
	  case TK_REGISTER:
	  case TK_NUMBER_HEX:
	  case TK_NUMBER:
		tokens[nr_token].type = rules[i].token_type;
		tokens[nr_token].precedence = OP_LV0;
		int max_len = sizeof(tokens[nr_token].str) - 1;  // 留1字节给\0

                // 检查是否超长
    		if (substr_len > max_len) {
        		printf("错误：数字/寄存器名字太长！\n");
        		return false;  // 拒绝
   		}
		strncpy(tokens[nr_token].str, substr_start, substr_len);
		tokens[nr_token].str[substr_len] = '\0';  // 必须手动结束
		nr_token++;
		break;
	  case TK_NOTEQ:
	  case TK_EQ:
		tokens[nr_token].type = rules[i].token_type;
		tokens[nr_token].precedence = OP_LV7;
		++nr_token;
		break;
	  case TK_AND:
		tokens[nr_token].type = rules[i].token_type;
		tokens[nr_token].precedence = OP_LV11;
		++nr_token;
		break;
	  case TK_OR:
		tokens[nr_token].type = rules[i].token_type;
		tokens[nr_token].precedence = OP_LV12;
		++nr_token;
		break;
	  case TK_NOTYPE:
		break;
          default: 
		printf("错误：表达式有误！\n");
		return false;
        }

        break;
      }
    }

    if (i == NR_REGEX) {
      printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  }

  return true;
}

uint32_t expr(char *e, bool *success) {
  if (!make_token(e)) {
    *success = false;
    return 0;
  }
  
  /* TODO: Insert codes to evaluate the expression. */
  *success = true;
  return eval(0,nr_token,success);
}

uint32_t eval(uint32_t p, uint32_t q, bool *success){
  if(p>q){//p>q,表达式不正确
    *success = false;
    return 0;
  }
  else if (p == q) {//单个token，分情况，数字直接取，寄存器要处理一下
    uint32_t tmp = 0;
    switch(tokens[p].type){
	case TK_NUMBER://十进制
		tmp = atoi(tokens[p].str);
		return tmp;
	case TK_NUMBER_HEX://十六
		tmp = 0;
		tmp = sscanf(tokens[p].str, "%x",&tmp);
		return tmp;
	case TK_REGISTER://寄存器中的值
		if(strcmp(tokens[p].str, "$eax"))
		    return cpu.eax;
		if(strcmp(tokens[p].str, "$ebx"))
		    return cpu.ebx; 
		if(strcmp(tokens[p].str, "$ecx"))
		    return cpu.ecx;
		if(strcmp(tokens[p].str, "$esp"))
		    return cpu.esp; 
		if(strcmp(tokens[p].str, "$ebp"))
		    return cpu.ebp;
		if(strcmp(tokens[p].str, "$esi"))
		    return cpu.esi;
		if(strcmp(tokens[p].str, "$edi"))
		    return cpu.edi;
		if(strcmp(tokens[p].str, "$eip"))
		    return cpu.eip; 
	default:
		*success = false;
		return 0;
    }
  }
  else if (check_parentheses(p,q,success)==true) {
    return eval(p+1,q-1,success);
  }
  else {
    
  }
  return 0;
}

bool check_parentheses(uint32_t p, uint32_t q, bool *success){
return true;


}
