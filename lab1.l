%{
#include <stdio.h>
%}
%%
"int"|"if"|"else"|"while"|"return"   { printf("KEYWORD: %s\n", yytext); }
[a-zA-Z][a-zA-Z0-9]*                 { printf("IDENTIFIER: %s\n", yytext); }
[0-9]+                               { printf("NUMBER: %s\n", yytext); }
"+"|"-"|"*"|"/"                      { printf("ARITHMETIC_OPERATOR: %s\n", yytext); }
";"|"{"|"}"                          { printf("DELIMITER: %s\n", yytext); }
%%
int yywrap() {
    return 1;
}
int main() {
    printf("Enter C++ code (Ctrl+D to end):\n");
 yylex();
    return 0;
}





