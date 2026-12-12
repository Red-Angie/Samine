#include "../includes/Lexer.hpp"
#include "../includes/Errors.hpp"

#include <cctype>
#include <utility>

using Token = Samine::Token;

char Samine::Lexer::peek() {
    if (cur >= src.size()) {
        throw Samine::Error("Out Of Bound!");
    }
    return src[cur];
}

char Samine::Lexer::PeekNext() {
    if (cur + 1 >= src.size()) {
        throw Samine::Error("Out Of Bound!");
    }
    return src[cur + 1];
}

void Samine::Lexer::advance() {
    if (cur >= src.size()) {
        throw Samine::Error("Out Of Bound!");
    }

    cur++;
    column++;
}

bool Samine::Lexer::isabovesrc() {
    return cur < src.size();
}

bool Samine::Lexer::ispeeknumber() {
    return isabovesrc() &&
           std::isdigit(static_cast<unsigned char>(peek()));
}

void Samine::Lexer::append(Token&& appendix) {
    Tokens.emplace_back(std::move(appendix));
}

void Samine::Lexer::TokenizeNumerical() {
    string numerical_digits;
    bool has_dot = false;

    while (isabovesrc() && (ispeeknumber() || peek() == '.')) {

        if (peek() == '.') {
            if (has_dot) {
                throw Samine::Error("Undefinable Numerical digit!");
            }

            has_dot = true;
            numerical_digits += '.';
            advance();
            continue;
        }

        numerical_digits += peek();
        advance();
    }

    std::optional<std::string> value = numerical_digits;

    if (has_dot) {
        append(Token(TokenType::FLOAT_LITERAL, line, column, std::move(value)));
    }
    else {
        append(Token(TokenType::INT_LITERAL, line, column, std::move(value)));
    }
}

void Samine::Lexer::TokenizeStrings() {
    string string_literals;

    if (isabovesrc() && peek() == '"') {
        advance();

        while (isabovesrc() && peek() != '"') {
            string_literals += peek();
            advance();
        }

        if (!isabovesrc()) {
            throw Samine::Error("Unterminated string literal!");
        }

        advance();
    }

    append(Token(TokenType::STRING_LITERAL, line, column, string_literals));
}

string Samine::Lexer::PeekString() {
    if (!isabovesrc()) {
        throw Samine::Error("Out Of Bound!");
    }

    string d(1, peek());
    return d;
}

void Samine::Lexer::TokenizeSymbols() {
    string symbol;

    if (!isabovesrc()) {
        return;
    }

    symbol += peek();
    advance();

    if (isabovesrc()) {
        string next_symbol = symbol + peek();

        if (Symbols.find(next_symbol) != Symbols.end()) {
            symbol = next_symbol;
            advance();
        }
    }

    auto it = Symbols.find(symbol);

    if (it != Symbols.end()) {
        TokenType second = it->second;
        append(Token(second, line, column, std::nullopt));
    }
    else {
        throw Samine::Error("Unknown symbol: " + symbol);
    }
}

bool isIdentifierStart(char c) {
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
}

bool isIdentifierChar(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

void Samine::Lexer::TokenizeIdentifers() {
    string ident;

    if (!isabovesrc() || !isIdentifierStart(peek())) {
        return;
    }

    while (isabovesrc() && isIdentifierChar(peek())) {
        ident += peek();
        advance();
    }

    auto it = Keywords.find(ident);

    if (it != Keywords.end()) {
        append(Token(it->second, line, column, std::nullopt));
    }
    else {
        append(Token(TokenType::IDENTIFIER, line, column, ident));
    }
}

std::vector<Token> Samine::Lexer::Tokenize(string src) {
    Samine::Lexer::src = src;
    while (isabovesrc()) {

        char c = peek();

        // Whitespace
        if (std::isspace(static_cast<unsigned char>(c))) {
            if (c == '\n') {
                line++;
                column = 0;
            }
            else {
                column++;
            }

            advance();
            continue;
        }

        // Numbers
        if (ispeeknumber()) {
            TokenizeNumerical();
            continue;
        }

        // Strings
        if (c == '"') {
            TokenizeStrings();
            continue;
        }

        // Identifiers and Keywords
        if (isIdentifierStart(c)) {
            TokenizeIdentifers();
            continue;
        }

        // Symbols
        TokenizeSymbols();
    }

    append(Token(TokenType::END_OF_FILE, line, column, std::nullopt));
    return Tokens;
}