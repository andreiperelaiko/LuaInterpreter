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

std::optional<TokStar> TokStar::tryParse(Stream& stream){
    if (stream.peek() == '*'){
        stream.get();
        return TokStar();
    }
    return std::nullopt;
}

std::optional<TokSlash> TokSlash::tryParse(Stream& stream){
    if (stream.peek() == '/'){
        stream.get();
        return TokSlash();
    }
    return std::nullopt;
}

std::optional<TokExp> TokExp::tryParse(Stream& stream){
    if (stream.peek() == '^'){
        stream.get();
        return TokExp();
    }
    return std::nullopt;
}

std::optional<TokAssign> TokAssign::tryParse(Stream& stream){
    if (stream.peek() == '='){
        stream.get();
        return TokAssign();
    }
    return std::nullopt;
}

std::optional<TokLParen> TokLParen::tryParse(Stream& stream){
    if (stream.peek() == '('){
        stream.get();
        return TokLParen();
    }
    return std::nullopt;
}

std::optional<TokRParen> TokRParen::tryParse(Stream& stream){
    if (stream.peek() == ')'){
        stream.get();
        return TokRParen();
    }
    return std::nullopt;
}

std::optional<TokComma> TokComma::tryParse(Stream& stream){
    if (stream.peek() == ','){
        stream.get();
        return TokComma();
    }
    return std::nullopt;
}

static bool isIdentChar(char c) {
    return std::isalnum(c) || c == '_';
}

static bool tryParseKeyword(Stream& stream, const std::string& keyword) {
    auto view = stream.peek(keyword.length());
    if (view == keyword) {
        size_t len = keyword.length();
        auto nextView = stream.peek(len + 1);
        if (nextView.length() > len && isIdentChar(nextView[len])) {
            return false;
        }
        for (size_t i = 0; i < len; ++i) {
            stream.get();
        }
        return true;
    }
    return false;
}

std::optional<TokIf> TokIf::tryParse(Stream& stream){
    if (tryParseKeyword(stream, "if")) {
        return TokIf();
    }
    return std::nullopt;
}

std::optional<TokWhile> TokWhile::tryParse(Stream& stream){
    if (tryParseKeyword(stream, "while")) {
        return TokWhile();
    }
    return std::nullopt;
}

std::optional<TokFor> TokFor::tryParse(Stream& stream){
    if (tryParseKeyword(stream, "for")) {
        return TokFor();
    }
    return std::nullopt;
}

std::optional<TokThen> TokThen::tryParse(Stream& stream){
    if (tryParseKeyword(stream, "then")) {
        return TokThen();
    }
    return std::nullopt;
}

std::optional<TokEnd> TokEnd::tryParse(Stream& stream){
    if (tryParseKeyword(stream, "end")) {
        return TokEnd();
    }
    return std::nullopt;
}

std::optional<TokDo> TokDo::tryParse(Stream& stream){
    if (tryParseKeyword(stream, "do")) {
        return TokDo();
    }
    return std::nullopt;
}

std::optional<TokNil> TokNil::tryParse(Stream& stream){
    if (tryParseKeyword(stream, "nil")) {
        return TokNil();
    }
    return std::nullopt;
}

std::optional<TokString> TokString::tryParse(Stream& stream){
    char quote = stream.peek();
    if (quote != '"' && quote != '\'') {
        return std::nullopt;
    }
    stream.get();
    std::string value;
    while (!stream.eof() && stream.peek() != quote) {
        value += stream.get();
    }
    if (!stream.eof()) {
        stream.get();
    }
    return TokString(value);
}

std::string TokString::getValue() {
    return value;
}

std::optional<TokIdent> TokIdent::tryParse(Stream& stream){
    char first = stream.peek();
    if (!std::isalpha(first) && first != '_') {
        return std::nullopt;
    }
    std::string value;
    while (isIdentChar(stream.peek())) {
        value += stream.get();
    }
    return TokIdent(value);
}

std::string TokNumber::getValue() {
    return value;
}

std::string TokIdent::getValue() const {
    return value;
}




Tokenizer::Tokenizer() : stream_() {}
Tokenizer::Tokenizer(const Stream& stream) : stream_(stream) {}
void Tokenizer::setStream(const Stream& stream) {
    stream_ = stream;
}

std::optional<Token> tryParse(Stream& stream){
    if (auto token = TokIf::tryParse(stream)) return token;
    if (auto token = TokWhile::tryParse(stream)) return token;
    if (auto token = TokFor::tryParse(stream)) return token;
    if (auto token = TokThen::tryParse(stream)) return token;
    if (auto token = TokEnd::tryParse(stream)) return token;
    if (auto token = TokDo::tryParse(stream)) return token;
    if (auto token = TokNil::tryParse(stream)) return token;
    
    if (auto token = TokIdent::tryParse(stream)) return token;
    if (auto token = TokNumber::tryParse(stream)) return token;
    if (auto token = TokString::tryParse(stream)) return token;
    
    if (auto token = TokPlus::tryParse(stream)) return token;
    if (auto token = TokMinus::tryParse(stream)) return token;
    if (auto token = TokStar::tryParse(stream)) return token;
    if (auto token = TokSlash::tryParse(stream)) return token;
    if (auto token = TokExp::tryParse(stream)) return token;
    if (auto token = TokAssign::tryParse(stream)) return token;
    
    if (auto token = TokLParen::tryParse(stream)) return token;
    if (auto token = TokRParen::tryParse(stream)) return token;
    if (auto token = TokComma::tryParse(stream)) return token;
    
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
    
    tokens.push_back(TokEof{});
    return tokens;
}

