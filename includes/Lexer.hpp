#include "Tokens.hpp"
#include <string>
#include <vector>   
using string = std::string;
namespace Samine
{
    class Lexer{
            int line; 
            int column;
            char peek();
            void advance();
            char PeekNext();
            int cur;
            Token TokenizeNumerical();
            Token TokenizeStrings();
            Token TokenizeSymbols();
            Token TokenizeIdentifers(); //also for keywords
            string src;
            public:
                std::vector<Token> Tokenize(string src);

        };
} 
