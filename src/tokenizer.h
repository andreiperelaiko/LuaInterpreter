#include <string>
#include <vector>
#include <optional>
#include <memory>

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


using Token = std::variant<
    TokNumber,
    TokPlus,
    TokMinus,
    TokStar,
    TokSlash,
    TokExp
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
