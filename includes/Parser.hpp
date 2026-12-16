#include "ast_nodes.hpp"
namespace Samine{
class Parser{
    size_t cur;
    Samine::Token Peek();
    void advance();
    Samine::Token PeekNext();
    Samine::Token PeekPrevious();
    
};
}