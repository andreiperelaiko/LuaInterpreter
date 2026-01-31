#include "parser.h"
#include <stdexcept>

Parser::Parser(std::span<const Token> tokens) : tokens_(tokens), current_(0) {}

const Token& Parser::peek(size_t offset) const {
    if (current_ + offset >= tokens_.size()) {
        throw std::runtime_error("Unexpected end of input");
    }
    return tokens_[current_ + offset];
}
const Token& Parser::get(){
    return tokens_[current_++];
}
bool Parser::eof() const  {
    return current_ >= tokens_.size();
}

std::unique_ptr<Stmt> Parser::parse_stmt() {
    auto token = peek();
    if(std::holds_alternative<TokIf>(token)) {
        get();
        auto condition = parse_expr();
        if (!std::holds_alternative<TokThen>(get())){
            throw std::runtime_error("Was expecting )");
        }
        auto block = parse_block();
        return std::make_unique<IfStmt>(std::move(condition), std::move(block));
    }
    else if (std::holds_alternative<TokWhile>(token)) {
        get();
        auto condition = parse_expr();
        if(!std::holds_alternative<TokDo>(get())){
            throw std::runtime_error("Was expecting do");
        }
        auto block = parse_block();
        return std::make_unique<WhileStmt>(std::move(condition), std::move(block));
    }
    else if (std::holds_alternative<TokFor>(token)) {
        get();
        if(!std::holds_alternative<TokIdent>(peek())) {
            throw std::runtime_error("Was expecting identifer");
        }
        auto ident = std::get<TokIdent>(get());
        if(!std::holds_alternative<TokAssign>(get())) {
            throw std::runtime_error("Was expecting =");
        }
        auto start = parse_expr();
        if(!std::holds_alternative<TokComma>(get())){
            throw std::runtime_error("Was expecting ,");
        }
        auto stop = parse_expr();
        if(!std::holds_alternative<TokComma>(get())){
            throw std::runtime_error("Was expecting ,");
        }
        auto step = parse_expr();
        if(!std::holds_alternative<TokDo>(get())){
            throw std::runtime_error("Was expecting do");
        }
        auto body = parse_block();
        return std::make_unique<ForStmt>(ident.getValue(), std::move(start), std::move(stop), std::move(step));
    }
    else if (std::holds_alternative<TokIdent>(token)){
        auto call_expr = parse_call();
        return std::make_unique<CallStmt>(std::move(call_expr));
    }
    return nullptr;
}

std::unique_ptr<Expr> Parser::parse_primary(){
    auto token = peek();
    if (std::holds_alternative<TokNumber>(token)){
        get();
        std::string value = std::get<TokNumber>(token).getValue();
        return std::make_unique<NumberExpr>(value);
    }
    else if (std::holds_alternative<TokString>(token)){
        get();
        std::string value = std::get<TokString>(token).getValue();
        return std::make_unique<StringExpr>(value);
    }
    else if (std::holds_alternative<TokNil>(token)){
        get();
        return std::make_unique<NilExpr>();
    }
    return nullptr;
}

std::unique_ptr<CallExpr> Parser::parse_call(){
    if(!std::holds_alternative<TokIdent>(peek())){
        throw std::runtime_error("Was expecting identifier");
    }
    auto id = std::get<TokIdent>(get()).getValue();
    if(!std::holds_alternative<TokLParen>(get())) {
        throw std::runtime_error("Was expecting (");
    }
    auto args = parse_exprs();
    if(!std::holds_alternative<TokRParen>(get())) {
        throw std::runtime_error("Was expecting )");
    }
    return std::make_unique<CallExpr>(id, std::move(args));
}

std::unique_ptr<Expr> Parser::parse_expr(size_t precedence) {
    std::unique_ptr<Expr> left = parse_nud();
    if (!left) {
        throw std::runtime_error("Expected expression");
    }
    
    while(true){
        if (eof()) break;
        
        auto op = tokenToBinOp(peek());
        if (!op){
            break;
        }
        size_t cur_precedence = getPrecedence(*op);
        if (cur_precedence < precedence){
            break; 
        }
        get();
        std::unique_ptr<Expr> right = parse_expr(cur_precedence + 1);
        if (!right) {
            throw std::runtime_error("Expected right operand");
        }
        left = std::make_unique<BinExpr>(*op, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<Expr> Parser::parse_nud(){
    if(std::holds_alternative<TokMinus>(peek())) {
        get();
        auto operand = parse_nud();
        return std::make_unique<UnOpExpr>(UnOp::Negate, std::move(operand));
    }
    else if (auto literal = parse_primary()){
        return literal;
    }
    else if (std::holds_alternative<TokIdent>(peek())){
        if (std::holds_alternative<TokLParen>(peek(1))) {
            return parse_call();
        }
        else{
            auto name = std::get<TokIdent>(get()).getValue();
            return std::make_unique<NameExpr>(name);
        }
    }
    else if (std::holds_alternative<TokLParen>(peek())){
        get();
        auto subexpr = parse_expr();
        if (!std::holds_alternative<TokRParen>(get())){
            throw std::runtime_error("Expected )");
        }
        return subexpr;
    }
    return nullptr;
};


std::vector<std::unique_ptr<Expr>> Parser::parse_exprs() {
    std::vector<std::unique_ptr<Expr>> exprs;
    if (eof() || std::holds_alternative<TokRParen>(peek())) {
        return exprs; // пустой список аргументов
    }
    
    while(true) {
        auto expr = parse_expr();
        if (!expr) {
            break;
        }
        exprs.push_back(std::move(expr));
        
        if (eof() || !std::holds_alternative<TokComma>(peek())) {
            break;
        }
        get();
    }
    return exprs;
}

std::unique_ptr<Block> Parser::parse_block(){
    auto block = std::make_unique<Block>();
    while(!eof()) {
        auto stmt = parse_stmt();
        if (!stmt) {
            break;
        }
        block->add_stmt(std::move(stmt));
    }
    return block;
}