#include "error.h"
#include "tokenizer.h"
#include <sstream>

bool SymbolToken::operator==(const SymbolToken& other) const {
    return name == other.name;
}

bool QuoteToken::operator==(const QuoteToken&) const {
    return true;
}

bool DotToken::operator==(const DotToken&) const {
    return true;
}

bool ConstantToken::operator==(const ConstantToken& other) const {
    return value == other.value;
}

bool BooleanToken::operator==(const BooleanToken& other) const {
    return value == other.value;
}

Tokenizer::Tokenizer(std::istream* in) : in_(in) {
    Next();
}

bool Tokenizer::IsEnd() {
    return !last_.has_value();
}

void Tokenizer::Next() {
    last_ = std::nullopt;
    while (in_->peek() != EOF && std::isspace(in_->peek())) {
        in_->get();
    }
    if (in_->peek() == EOF) {
        return;
    }
    char c = in_->get();
    if (c == '\'') {
        last_ = QuoteToken{};
        return;
    } else if (c == '(') {
        last_ = BracketToken::OPEN;
        return;
    } else if (c == ')') {
        last_ = BracketToken::CLOSE;
        return;
    } else if (c == '.') {
        last_ = DotToken{};
        return;
    } else if (c == '#') {
        if (in_->peek() == EOF) {
            throw SyntaxError("no boolean constant after #");
        }
        c = in_->get();
        if (c == 'f') {
            last_ = BooleanToken{false};
            return;
        }
        if (c == 't') {
            last_ = BooleanToken{true};
            return;
        }
        throw SyntaxError("no boolean constant after #");
    } else if (std::isdigit(c) || c == '-' || c == '+') {
        if ((c == '-' || c == '+') && !std::isdigit(in_->peek())) {
            if (c == '-') {
                last_ = SymbolToken{"-"};
            } else {
                last_ = SymbolToken{"+"};
            }
            return;
        }
        int64_t val = 0;
        bool neg = false;
        if (isdigit(c)) {
            val = c - '0';
        } else if (c == '-') {
            neg = true;
        }
        while (in_->peek() != EOF && std::isdigit(in_->peek())) {
            val = val * 10 + in_->get() - '0';
        }
        if (neg) {
            val = -val;
        }
        last_ = ConstantToken{val};
    } else {
        std::string s(1, c);
        std::string allowed = "<=>*/#?!-";
        while (in_->peek() != EOF && (std::isdigit(in_->peek()) || std::isalpha(in_->peek()) ||
                                      allowed.find(in_->peek()) != std::string::npos)) {
            s += in_->get();
        }
        last_ = SymbolToken{s};
    }
}

Token Tokenizer::GetToken() {
    return *last_;
}

std::vector<Token> Read(const std::string& s) {
    std::istringstream ss(s);
    Tokenizer t(&ss);
    std::vector<Token> res;
    while (!t.IsEnd()) {
        res.push_back(t.GetToken());
        t.Next();
    }
    return res;
}
