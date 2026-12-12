#pragma once

#include "Tokens.hpp"
#include <string>
#include <vector>   
#include <unordered_map>
using string = std::string;
namespace Samine
{
    class Lexer{
            int line = 1; 
            int column = 0 ;
            std::vector<Token> Tokens;
            //Helper Function
            char peek();
            void advance();
            char PeekNext();
            bool isabovesrc();
            bool ispeeknumber();
            void append(Token&& appendix);
            string PeekString();
            size_t cur;
            void TokenizeNumerical();
            void TokenizeStrings();
            void TokenizeSymbols();
            void TokenizeIdentifers(); //also for keywords
            
            string src;
                std::unordered_map<std::string, TokenType> Keywords = {
    {"int", TokenType::TYPE_INT},
    {"bigint", TokenType::TYPE_BIGINT},
    {"uint", TokenType::TYPE_UINT},
    {"biguint", TokenType::TYPE_BIGUINT},
    {"float", TokenType::TYPE_FLOAT},
    {"bigfloat", TokenType::TYPE_BIGFLOAT},
    {"string", TokenType::TYPE_STRING},
    {"bool", TokenType::TYPE_BOOL},

    {"let", TokenType::LET},
    {"var", TokenType::VAR},
    {"if", TokenType::IF},
    {"else", TokenType::ELSE},
    {"while", TokenType::WHILE},
    {"for", TokenType::FOR},
    {"import", TokenType::IMPORT},
    {"export", TokenType::EXPORT},
    {"func", TokenType::FUNCTION},
    {"return", TokenType::RETURN},
    {"break", TokenType::BREAK},
    {"continue", TokenType::CONTINUE},

    {"true", TokenType::TRUE_LITERAL},
    {"false", TokenType::FALSE_LITERAL}
};
std::unordered_map<std::string, TokenType> Symbols = {
    {"+", TokenType::ADD},
    {"-", TokenType::SUB},
    {"*", TokenType::MUL},
    {"/", TokenType::DIV},
    {"%", TokenType::MOD},

    {"=", TokenType::ASSIGN},
    {"+=", TokenType::ADD_ASSIGN},
    {"-=", TokenType::SUB_ASSIGN},
    {"*=", TokenType::MUL_ASSIGN},
    {"/=", TokenType::DIV_ASSIGN},

    {"==", TokenType::EQUAL},
    {"!=", TokenType::NOT_EQUAL},
    {">", TokenType::GREATER_THAN},
    {">=", TokenType::GREATER_THAN_EQUAL},
    {"<", TokenType::LESSER_THAN},
    {"<=", TokenType::LESSER_THAN_EQUAL},

    {"&&", TokenType::AND},
    {"||", TokenType::OR},
    {"!", TokenType::NOT},

    {"(", TokenType::LPAREN},
    {")", TokenType::RPAREN},
    {"{", TokenType::LBRACE},
    {"}", TokenType::RBRACE},
    {"[", TokenType::LBRACKET},
    {"]", TokenType::RBRACKET},

    {":", TokenType::COLON},
    {";", TokenType::SEMI_COLON},
    {",", TokenType::COMMA},
    {".", TokenType::DOT},
    {"->", TokenType::POINTER}
};
            public:
                std::vector<Token> Tokenize(string src);

        };
} 
