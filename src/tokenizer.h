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

struct TokNumber{
public:
    TokNumber(const std::string& value) : value(value) {};
    static std::optional<TokNumber> tryParse(Stream& stream);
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

using Token = std::variant<
    TokNumber,
    TokPlus,
    TokMinus
>;

class Tokenizer {
public:
    Tokenizer();
    explicit Tokenizer(const Stream& source);

    void setStream(const Stream& source);
    std::vector<Token> tokenize();

private:
    Stream stream_;
};
