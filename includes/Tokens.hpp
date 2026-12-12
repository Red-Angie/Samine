#include <string>
#include <vector>
#include <optional>
namespace Samine{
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
    BOOL_LITERAL,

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
};
}