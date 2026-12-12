#pragma once

#include <string>
#include <vector>
#include <optional>
namespace Samine{
using optionalstring =  std::optional<std::string>;
enum class TokenType {
    // Types
    TYPE_INT,
    TYPE_BIGINT,
    TYPE_UINT,
    TYPE_BIGUINT,
    TYPE_FLOAT,
    TYPE_BIGFLOAT,
    TYPE_STRING,
    TYPE_BOOL,

    // Keywords
    LET,
    VAR,
    IF,
    ELSE,
    WHILE,
    FOR,
    IMPORT,
    EXPORT,
    FUNCTION,
    RETURN,
    BREAK,
    CONTINUE,

    // Arithmetic Operators
    ADD,                // +
    SUB,                // -
    MUL,                // *
    DIV,                // /
    MOD,                // %

    // Assignment Operators
    ASSIGN,             // =
    ADD_ASSIGN,         // +=
    SUB_ASSIGN,         // -=
    MUL_ASSIGN,         // *=
    DIV_ASSIGN,         // /=

    // Comparison Operators
    EQUAL,              // ==
    NOT_EQUAL,          // !=
    GREATER_THAN,       // >
    GREATER_THAN_EQUAL, // >=
    LESSER_THAN,        // <
    LESSER_THAN_EQUAL,  // <=

    // Logical Operators
    AND,                // &&
    OR,                 // ||
    NOT,                // !

    // Literals
    IDENTIFIER,
    INT_LITERAL,
    FLOAT_LITERAL,
    STRING_LITERAL,
    TRUE_LITERAL,
    FALSE_LITERAL,
    // Parentheses
    LPAREN,             // (
    RPAREN,             // )

    // Braces
    LBRACE,             // {
    RBRACE,             // }

    // Brackets
    LBRACKET,           // [
    RBRACKET,           // ]

    // Special Characters
    COLON,              // :
    SEMI_COLON,         // ;
    COMMA,              // ,
    DOT,                // .
    POINTER,            // ->
    // Other
    END_OF_FILE
};
struct Token{
    std::optional<std::string> Value;
    TokenType type;
    int line;
    int column;

    Token(TokenType tp, int ln, int cl, optionalstring val) : type(tp), line(ln), column(cl),Value(val) {}
};
}