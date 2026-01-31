#include<vector>
#include<memory>
#include<span>
#include<optional>
#include "tokenizer.h"

// Grammar: http://lua-users.org/wiki/LuaFourOneGrammar

/*
expr  --> primary
        | name
        | expr binop expr
        | unop expr
*/
struct Expr {
    virtual ~Expr() = default;
};

struct CallExpr : Expr {
    CallExpr(const std::string& callee, std::vector<std::unique_ptr<Expr>> args) : callee(callee), args(std::move(args)) {};
    std::string callee;
    std::vector<std::unique_ptr<Expr>> args;
};

struct NameExpr : Expr {
    NameExpr(const std::string& name) : name(name) {};
    std::string name;
};

// Precedence https://www.lua.org/pil/3.5.html
enum class BinOp {
    Add, Sub, 
    Mul, Div
};

inline size_t getPrecedence(BinOp op) {
    return static_cast<size_t>(op);
}

inline std::optional<BinOp> tokenToBinOp(const Token& token) {
    if (std::holds_alternative<TokPlus>(token)) {
        return BinOp::Add;
    } else if (std::holds_alternative<TokMinus>(token)) {
        return BinOp::Sub;
    } else if (std::holds_alternative<TokStar>(token)) {
        return BinOp::Mul;
    } else if (std::holds_alternative<TokSlash>(token)) {
        return BinOp::Div;
    }
    return std::nullopt;
}

struct BinExpr : Expr{
    BinExpr(BinOp op, std::unique_ptr<Expr>&& lhs, std::unique_ptr<Expr>&& rhs): op(op), lhs(std::move(lhs)), rhs(std::move(rhs)) {};
    BinOp op;
    std::unique_ptr<Expr> lhs;
    std::unique_ptr<Expr> rhs;
};

enum class UnOp{
    Negate,
};

struct UnOpExpr: Expr{
    UnOpExpr(UnOp op, std::unique_ptr<Expr>&& operand) : op(op), operand(std::move(operand)) {};
    UnOp op;
    std::unique_ptr<Expr> operand;
};

/*
primary  --> NIL 
           | number 
           | literal
*/

struct NilExpr : Expr {};

struct NumberExpr : Expr {
    NumberExpr() : value("0") {};
    NumberExpr(std::string value) : value(value) {};
    std::string value;
};

struct StringExpr: Expr {
    StringExpr(): value("") {};
    StringExpr(std::string value): value(value) {};
    std::string value;
};

/*
stmt  --> var { ',' var } '=' exprs
        | call
        | WHILE expr DO block END
        | IF expr THEN block END
        | FOR name '=' expr ',' expr [',' expr] DO block END
*/
struct Stmt {
    virtual ~Stmt() = default;
};

struct Block;

struct AssignStmt {
    std::vector<std::unique_ptr<Expr>> vars;
    std::vector<std::unique_ptr<Expr>> values;
};

struct CallStmt : Stmt{
    CallStmt(std::unique_ptr<CallExpr>&& call) : call(std::move(call)) {};
    std::unique_ptr<CallExpr> call;    
};

struct IfStmt: Stmt {
    IfStmt(std::unique_ptr<Expr> condition, std::unique_ptr<Block> body) : condition(std::move(condition)), body(std::move(body)) {};
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Block> body;
};

struct WhileStmt: Stmt {
    WhileStmt(std::unique_ptr<Expr> condition, std::unique_ptr<Block> body) : condition(std::move(condition)), body(std::move(body)) {};
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Block> body;
};

struct ForStmt: Stmt {
    ForStmt(std::string var, std::unique_ptr<Expr> start, std::unique_ptr<Expr> stop, std::unique_ptr<Expr> step): var(var), start(std::move(start)), stop(std::move(stop)), step(std::move(step)) {}
    std::string var;
    std::unique_ptr<Expr> start;
    std::unique_ptr<Expr> stop;
    std::unique_ptr<Expr> step;
};

struct Block {
    std::vector<std::unique_ptr<Stmt>> stmts;
    void add_stmt(std::unique_ptr<Stmt> stmt){
        stmts.push_back(std::move(stmt));
    }
};

class Parser {
public:
    Parser(std::span<const Token> tokens);
    std::unique_ptr<Block> parse_block();
    std::unique_ptr<Stmt> parse_stmt();
    std::unique_ptr<Expr> parse_expr(size_t precedence = 0);
    std::vector<std::unique_ptr<Expr>> parse_exprs();
    std::unique_ptr<Expr> parse_primary();
    std::unique_ptr<CallExpr> parse_call();

private:
    
    std::unique_ptr<Expr> parse_nud();
    const Token& peek(size_t offset = 0) const;
    const Token& get();
    bool eof() const;
    std::span<const Token> tokens_;
    size_t current_;
};

