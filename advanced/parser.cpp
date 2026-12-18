#include <error.h>
#include <parser.h>

std::shared_ptr<Object> ReadList(Tokenizer* tokenizer) {
    if (tokenizer->IsEnd()) {
        throw SyntaxError("hz");
    }
    Token t = tokenizer->GetToken();
    if (std::holds_alternative<BracketToken>(t)) {
        if (*std::get_if<BracketToken>(&t) == BracketToken::CLOSE) {
            tokenizer->Next();
            return nullptr;
        }
    }
    auto first = Read(tokenizer);
    if (tokenizer->IsEnd()) {
        throw SyntaxError("hz");
    }
    t = tokenizer->GetToken();
    if (std::holds_alternative<DotToken>(t)) {
        tokenizer->Next();
        auto second = Read(tokenizer);
        if (tokenizer->IsEnd()) {
            throw SyntaxError("hz");
        }
        t = tokenizer->GetToken();
        if (std::holds_alternative<BracketToken>(t)) {
            if (*std::get_if<BracketToken>(&t) == BracketToken::CLOSE) {
                tokenizer->Next();
                return std::make_shared<Cell>(first, second);
            }
        }
        throw SyntaxError("hz");
    }
    auto second = ReadList(tokenizer);
    return std::make_shared<Cell>(first, second);
}

std::shared_ptr<Object> Read(Tokenizer* tokenizer) {
    if (tokenizer->IsEnd()) {
        throw SyntaxError("hz");
    }
    Token t = tokenizer->GetToken();
    if (std::holds_alternative<SymbolToken>(t)) {
        tokenizer->Next();
        return std::make_shared<Symbol>(std::get_if<SymbolToken>(&t)->name);
    }
    if (std::holds_alternative<ConstantToken>(t)) {
        tokenizer->Next();
        return std::make_shared<Number>(std::get_if<ConstantToken>(&t)->value);
    }
    if (std::holds_alternative<BooleanToken>(t)) {
        tokenizer->Next();
        return std::make_shared<Boolean>(std::get_if<BooleanToken>(&t)->value);
    }
    if (std::holds_alternative<BracketToken>(t)) {
        if (*std::get_if<BracketToken>(&t) == BracketToken::OPEN) {
            tokenizer->Next();
            return ReadList(tokenizer);
        }
    }
    if (std::holds_alternative<QuoteToken>(t)) {
        tokenizer->Next();
        auto value = Read(tokenizer);
        auto args = std::make_shared<Cell>(value, nullptr);
        return std::make_shared<Cell>(std::make_shared<Symbol>("quote"), args);
    }
    throw SyntaxError("hz");
}
