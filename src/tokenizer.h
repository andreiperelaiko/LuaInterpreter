#include <string>
#include <vector>
#include <optional>
#include <memory>
#include <variant>

class Stream {
public:
    Stream();
    explicit Stream(const std::string& source);
    char peek() const;
    std::string_view peek(int length) const;
    char get();
    bool eof() const;
    void skipWhitespace();

private:
    std::string source_;
    size_t offset_;
};

// Lua tokens: https://hackage.haskell.org/package/language-lua-0.11.0.1/docs/Language-Lua-Token.html


struct TokNumber{
public:
    TokNumber(const std::string& value) : value(value) {};
    static std::optional<TokNumber> tryParse(Stream& stream);
    std::string getValue();
private:
    std::string value;
};

struct TokPlus{
public:
    static std::optional<TokPlus> tryParse(Stream& stream);
};

struct TokMinus{
public:
    static std::optional<TokMinus> tryParse(Stream& stream);
};

struct TokStar{
public:
    static std::optional<TokStar> tryParse(Stream& stream);
};

struct TokSlash{
public:
    static std::optional<TokSlash> tryParse(Stream& stream);
};

struct TokExp{
public:
    static std::optional<TokExp> tryParse(Stream& stream);
};

struct TokIf{
public:
    static std::optional<TokIf> tryParse(Stream& stream);
};

struct TokWhile{
public: 
    static std::optional<TokWhile> tryParse(Stream& stream);
};

struct TokIdent{
public:
    TokIdent(const std::string& value) : value(value) {};
    static std::optional<TokIdent> tryParse(Stream& stream);
    std::string getValue() const;
private:
    std::string value;
};

struct TokAssign{
public: 
    static std::optional<TokAssign> tryParse(Stream& stream);
};

struct TokLParen{
public:
    static std::optional<TokLParen> tryParse(Stream& stream);
};

struct TokRParen{
public:
    static std::optional<TokRParen> tryParse(Stream& stream);
};

struct TokFor{
public:
    static std::optional<TokFor> tryParse(Stream& stream);
};

struct TokThen{
public:
    static std::optional<TokThen> tryParse(Stream& stream);
};

struct TokEnd{
public:
    static std::optional<TokEnd> tryParse(Stream& stream);
};


struct TokEof{};

struct TokDo{
public:
    static std::optional<TokDo> tryParse(Stream& stream);
};

struct TokComma{
public:
    static std::optional<TokComma> tryParse(Stream& stream);
};

struct TokNil{
public:
    static std::optional<TokNil> tryParse(Stream& stream);
};

struct TokString{
public:
    TokString(const std::string& value) : value(value) {};
    static std::optional<TokString> tryParse(Stream& stream);
    std::string getValue();
private:
    std::string value;
};


using Token = std::variant<
    TokNumber,
    TokPlus,
    TokMinus,
    TokStar,
    TokSlash,
    TokExp,
    TokIf,
    TokWhile,
    TokFor,
    TokThen,
    TokEnd,
    TokIdent,
    TokAssign,
    TokLParen,
    TokRParen,
    TokEof,
    TokDo,
    TokComma,
    TokNil,
    TokString
>;

class Tokenizer {
public:
    Tokenizer();
    explicit Tokenizer(const Stream& source);
    void setStream(const Stream& stream);
    std::vector<Token> tokenize();

private:
    Stream stream_;
};
