#pragma once
#include <exception>
#include <string>

namespace Samine
{
   using string = std::string;
  class Error: public std::exception{
    private:
        string msg;
    public:
        Error(std::string msg) : msg(msg) {} //Error msg Construtucter
    const char* what() const noexcept override {
    return msg.c_str();
}

  };  

} 
