#pragma once
#include<vector>
#include"Token.h"

using namespace std;

class Parser{

    private:
        vector<Token>tokens;
        size_t posicion;


    public:

        Parser(const vector<Token>&lista_tokens);

        Token getToken();
        Token getNextToken();

        bool parse_Program();
        bool parse_block();
        bool parse_statement();
        bool parse_function_def();
        bool parse_for_stmt();
        bool parse_return_stmt();
        bool parse_macro_call();
        bool parse_param_list();
        bool parse_param();
        bool parse_arg_list();
        bool parse_expression();
        bool parse_assign_expr();
        bool parse_logical_and_expr();
        bool parse_comparasion_expr();
        bool parse_range_expr();
        bool parse_additive_expr();
        bool parse_mult_expr();
        bool parse_primary_expr();
        bool parse_func_call();



};