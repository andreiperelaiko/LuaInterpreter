#include "tokenizer.h"
#include <cctype>

Stream::Stream() : source_(""), offset_(0) {}
Stream::Stream(const std::string& source) : source_(source), offset_(0) {}

char Stream::peek() const {
    if (eof()) return '\0';
    return source_[offset_];
}

std::string_view Stream::peek(int count) const {
    return std::string_view(source_).substr(offset_, count);
}

char Stream::get() {
    if (eof()) return '\0';
    return source_[offset_++];
}

bool Stream::eof() const {
    return offset_ >= source_.size();
}

void Stream::skipWhitespace(){
    while(std::isspace(peek())){
        get();
    } 
}



std::optional<TokNumber> TokNumber::tryParse(Stream& stream){
    if (!std::isdigit(stream.peek())){
        return std::nullopt;
    }
    std::string value = "";
    while(std::isdigit(stream.peek())) {
        value += stream.get();
    }
    return TokNumber(value);
}

std::optional<TokPlus> TokPlus::tryParse(Stream& stream){
    if (stream.peek() == '+'){
        stream.get();
        return TokPlus();
    }
    return std::nullopt;
}

std::optional<TokMinus> TokMinus::tryParse(Stream& stream){
    if (stream.peek() == '-'){
        stream.get();
        return TokMinus();
    }
    return std::nullopt;
}


Tokenizer::Tokenizer() : stream_() {}
Tokenizer::Tokenizer(const Stream& stream) : stream_(stream) {}
void Tokenizer::setStream(const Stream& stream) {
    stream_ = stream;
}

std::optional<Token> tryParse(Stream& stream){
    if (auto token = TokNumber::tryParse(stream)) return token;
    if (auto token = TokPlus::tryParse(stream)) return token;
    if (auto token = TokMinus::tryParse(stream)) return token;
    return std::nullopt;
}

std::vector<Token> Tokenizer::tokenize() {
    std::vector<Token> tokens;
    
    while (!stream_.eof()) {
        stream_.skipWhitespace();
        if (stream_.eof()) break;
        
        if (auto token = tryParse(stream_)) {
            tokens.push_back(*token);
        }
    }
    
    return tokens;
}

