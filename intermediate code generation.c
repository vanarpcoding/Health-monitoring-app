#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#define max 100
char expr[max];
char postfix[max];
char stack[max];
int top=-1;
char tempvar='z';
int precedence(char op)
{
 if(op=='+'||op=='-')return 1;
 if(op=='*'||op=='/')return 2;
 return 0;
}

void push(char c)
{
 stack[++top]=c;
}
char pop()
{
 return(top==-1)?'\0':stack[top--];
}
void infixtopostfix(char*infix,char*postfix)
{
 int k=0;
 for(int i =0;infix[i];i++)
 {
  char c = infix[i];
  if(isalnum(c))//operand
  {
   postfix[k++]=c;
   }
   else if(c=='(')
   {
	   push(c);
   }
   else if(c==')')
   {
	   while(top!=-1&&stack[top]!='(')
	   {
		   postfix[k++]=pop();
	   }
	   pop();
   }
   else{
	   while(top!=-1 && precedence(stack[top])>=precedence(c))
	   {
		   postfix[k++]=pop();
	   }
	   push(c);
   }
 }
 while(top!=-1)
 {
	 postfix[k++]=pop();
 }
 postfix[k]='\0';
}
void generateTAC(char * postfix,char lhs)
{
int temptop=-1;
char tempstack[max];
for(int i =0;postfix[i];i++)
{
	char c = postfix[i];
	if(isalnum(c))
	{
		tempstack[++temptop]=c;
	}
	else{
		char op2=tempstack[temptop--];
		char op1=tempstack[temptop--];
		char sres=tempvar--;
		printf("%c=%c %c %c\n",res,op1,c,op2);
		tempvar[++temptop]=res;
	}
}
printf("%c=%c\n",lhs,tempstack[temptop]);
}
void main()
{
	printf("Enter the input expression\n");
	scanf("%s",expr);
	char lhs=expr[0];
	char rhs[max];
	strcpy(rhs,expr+2);
	infixtopostfix(rhs,postfix);
	printf("The postfix expression is %s",postfix);
	
	printf("The three address code is");
	generateTAC(postfix,lhs);
}
	