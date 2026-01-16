#include "tokenizer.h"
#include <iostream>

int main() {
    std::string s = "12+13-14";
    Stream stream(s);
    Tokenizer tokenizer;
    tokenizer.setStream(stream);
    std::vector<Token> tokens = tokenizer.tokenize();
    for (auto token: tokens){
        if (std::holds_alternative<TokNumber>(token)){
            auto number = std::get<TokNumber>(token);
            std::cout << "TokNumber(" << number.getValue() << ") ";
        }
        else if (std::holds_alternative<TokPlus>(token)){
            std::cout << "TokPlus ";
        }
        else if (std::holds_alternative<TokMinus>(token)){
            std::cout << "TokMinus ";
        }
        else{
            std::cout << "ERROR";
        }
    }
    return 0;
}

