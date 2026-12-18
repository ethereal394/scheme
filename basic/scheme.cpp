#include "scheme.h"

#include <sstream>

std::shared_ptr<Object> Calc(std::shared_ptr<Object> obj);

int64_t NextNumber(std::shared_ptr<Object>& list) {
    if (Is<Cell>(list)) {
        auto c = As<Cell>(list);
        auto f = c->GetFirst();
        auto cur = Calc(f);
        if (Is<Number>(cur)) {
            list = c->GetSecond();
            return As<Number>(cur)->GetValue();
        } else {
            throw RuntimeError("hz");
        }
    } else {
        throw RuntimeError("hz");
    }
}

bool NextBoolean(std::shared_ptr<Object>& list) {
    if (Is<Cell>(list)) {
        auto c = As<Cell>(list);
        auto f = c->GetFirst();
        auto cur = Calc(f);
        if (Is<Boolean>(cur)) {
            list = c->GetSecond();
            return As<Boolean>(cur)->GetValue();
        } else {
            throw RuntimeError("hz");
        }
    } else {
        throw RuntimeError("hz");
    }
}

std::shared_ptr<Object> NextValue(std::shared_ptr<Object>& list) {
    if (Is<Cell>(list)) {
        auto c = As<Cell>(list);
        auto f = c->GetFirst();
        auto cur = Calc(f);
        list = c->GetSecond();
        return cur;
    } else {
        throw RuntimeError("hz");
    }
}

std::shared_ptr<Object> Plus(std::shared_ptr<Object> list) {
    int64_t res = 0;
    while (list) {
        res += NextNumber(list);
    }
    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Multiply(std::shared_ptr<Object> list) {
    int64_t res = 1;
    while (list) {
        res *= NextNumber(list);
    }
    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Divide(std::shared_ptr<Object> list) {
    int64_t res = NextNumber(list);
    while (list) {
        int64_t value = NextNumber(list);
        if (value == 0) {
            throw RuntimeError("division by zero");
        }
        res /= value;
    }
    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Minus(std::shared_ptr<Object> list) {
    int64_t res = NextNumber(list);
    if (!list) {
        return std::make_shared<Number>(-res);
    }
    while (list) {
        res -= NextNumber(list);
    }
    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Min(std::shared_ptr<Object> list) {
    int64_t res = NextNumber(list);
    while (list) {
        int64_t value = NextNumber(list);
        res = std::min(res, value);
    }
    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Max(std::shared_ptr<Object> list) {
    int64_t res = NextNumber(list);
    while (list) {
        int64_t value = NextNumber(list);
        res = std::max(res, value);
    }
    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Abs(std::shared_ptr<Object> list) {
    int64_t res = NextNumber(list);
    if (list) {
        throw RuntimeError("many args");
    }
    res = std::abs(res);
    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Greater(std::shared_ptr<Object> list) {
    if (!list) {
        return std::make_shared<Boolean>(true);
    }
    int64_t a = NextNumber(list);
    bool res = true;
    while (list && res) {
        int64_t b = NextNumber(list);
        if (a <= b) {
            res = false;
        }
        a = b;
    }
    return std::make_shared<Boolean>(res);
}

std::shared_ptr<Object> Equal(std::shared_ptr<Object> list) {
    if (!list) {
        return std::make_shared<Boolean>(true);
    }
    int64_t a = NextNumber(list);
    bool res = true;
    while (list && res) {
        int64_t b = NextNumber(list);
        if (a != b) {
            res = false;
        }
        a = b;
    }
    return std::make_shared<Boolean>(res);
}

std::shared_ptr<Object> Less(std::shared_ptr<Object> list) {
    if (!list) {
        return std::make_shared<Boolean>(true);
    }
    int64_t a = NextNumber(list);
    bool res = true;
    while (list && res) {
        int64_t b = NextNumber(list);
        if (a >= b) {
            res = false;
        }
        a = b;
    }
    return std::make_shared<Boolean>(res);
}

std::shared_ptr<Object> GreaterEqual(std::shared_ptr<Object> list) {
    if (!list) {
        return std::make_shared<Boolean>(true);
    }
    int64_t a = NextNumber(list);
    bool res = true;
    while (list && res) {
        int64_t b = NextNumber(list);
        if (a < b) {
            res = false;
        }
        a = b;
    }
    return std::make_shared<Boolean>(res);
}

std::shared_ptr<Object> LessEqual(std::shared_ptr<Object> list) {
    if (!list) {
        return std::make_shared<Boolean>(true);
    }
    int64_t a = NextNumber(list);
    bool res = true;
    while (list && res) {
        int64_t b = NextNumber(list);
        if (a > b) {
            res = false;
        }
        a = b;
    }
    return std::make_shared<Boolean>(res);
}

std::shared_ptr<Object> IsNumber(std::shared_ptr<Object> list) {
    bool res = true;
    while (list && res) {
        if (Is<Cell>(list)) {
            auto c = As<Cell>(list);
            auto f = c->GetFirst();
            auto cur = Calc(f);
            if (!Is<Number>(cur)) {
                res = false;
            }
            list = c->GetSecond();
        } else {
            throw RuntimeError("hz");
        }
    }
    return std::make_shared<Boolean>(res);
}

std::shared_ptr<Object> IsBoolean(std::shared_ptr<Object> list) {
    bool res = true;
    while (list && res) {
        if (Is<Cell>(list)) {
            auto c = As<Cell>(list);
            auto f = c->GetFirst();
            auto cur = Calc(f);
            if (!Is<Boolean>(cur)) {
                res = false;
            }
            list = c->GetSecond();
        } else {
            throw RuntimeError("hz");
        }
    }
    return std::make_shared<Boolean>(res);
}

std::shared_ptr<Object> Not(std::shared_ptr<Object> list) {
    if (Is<Cell>(list)) {
        auto c = As<Cell>(list);
        if (c->GetSecond()) {
            throw RuntimeError("many args");
        }
        auto f = c->GetFirst();
        auto cur = Calc(f);
        bool res = false;
        if (Is<Boolean>(cur)) {
            res = !As<Boolean>(cur)->GetValue();
        }
        return std::make_shared<Boolean>(res);
    } else {
        throw RuntimeError("hz");
    }
}

std::shared_ptr<Object> And(std::shared_ptr<Object> list) {
    std::shared_ptr<Object> res = std::make_shared<Boolean>(true);
    while (list) {
        res = NextValue(list);
        if (Is<Boolean>(res) && !As<Boolean>(res)->GetValue()) {
            return res;
        }
    }
    return res;
}

std::shared_ptr<Object> Or(std::shared_ptr<Object> list) {
    std::shared_ptr<Object> res = std::make_shared<Boolean>(false);
    while (list) {
        res = NextValue(list);
        if (!Is<Boolean>(res) || As<Boolean>(res)->GetValue()) {
            return res;
        }
    }
    return res;
}

std::shared_ptr<Object> IsPair(std::shared_ptr<Object> list) {
    auto cur = NextValue(list);
    if (list) {
        throw RuntimeError("many args");
    }
    return std::make_shared<Boolean>(Is<Cell>(cur));
}

std::shared_ptr<Object> IsNull(std::shared_ptr<Object> list) {
    auto cur = NextValue(list);
    if (list) {
        throw RuntimeError("many args");
    }
    return std::make_shared<Boolean>(cur == nullptr);
}

std::shared_ptr<Object> IsList(std::shared_ptr<Object> list) {
    auto cur = NextValue(list);
    if (list) {
        throw RuntimeError("many args");
    }
    while (cur) {
        if (Is<Cell>(cur)) {
            cur = As<Cell>(cur)->GetSecond();
        } else {
            return std::make_shared<Boolean>(false);
        }
    }
    return std::make_shared<Boolean>(true);
}

std::shared_ptr<Object> Cons(std::shared_ptr<Object> list) {
    auto first = NextValue(list);
    auto second = NextValue(list);
    if (list) {
        throw RuntimeError("hz");
    }
    return std::make_shared<Cell>(first, second);
}

std::shared_ptr<Object> Car(std::shared_ptr<Object> list) {
    auto cur = NextValue(list);
    if (list || !Is<Cell>(cur)) {
        throw RuntimeError("hz");
    }
    return As<Cell>(cur)->GetFirst();
}

std::shared_ptr<Object> Cdr(std::shared_ptr<Object> list) {
    auto cur = NextValue(list);
    if (list || !Is<Cell>(cur)) {
        throw RuntimeError("hz");
    }
    return As<Cell>(cur)->GetSecond();
}

std::shared_ptr<Object> List(std::shared_ptr<Object> list) {
    if (!list) {
        return nullptr;
    }
    auto first = NextValue(list);
    auto second = List(list);
    return std::make_shared<Cell>(first, second);
}

std::shared_ptr<Object> ListRef(std::shared_ptr<Object> list) {
    auto cur = NextValue(list);
    int64_t index = NextNumber(list);
    if (list || index < 0) {
        throw RuntimeError("hz");
    }
    while (index > 0) {
        if (!Is<Cell>(cur)) {
            throw RuntimeError("hz");
        }
        cur = As<Cell>(cur)->GetSecond();
        --index;
    }
    if (!Is<Cell>(cur)) {
        throw RuntimeError("hz");
    }
    return As<Cell>(cur)->GetFirst();
}

std::shared_ptr<Object> ListTail(std::shared_ptr<Object> list) {
    auto cur = NextValue(list);
    int64_t index = NextNumber(list);
    if (list || index < 0) {
        throw RuntimeError("hz");
    }
    while (index > 0) {
        if (!Is<Cell>(cur)) {
            throw RuntimeError("hz");
        }
        cur = As<Cell>(cur)->GetSecond();
        --index;
    }
    return cur;
}

std::shared_ptr<Object> Quote(std::shared_ptr<Object> list) {
    if (!Is<Cell>(list)) {
        throw SyntaxError("hz");
    }
    auto c = As<Cell>(list);
    if (c->GetSecond()) {
        throw SyntaxError("hz");
    }
    return c->GetFirst();
}

std::shared_ptr<Object> Calc(std::shared_ptr<Object> obj) {
    if (!obj) {
        throw RuntimeError("hz");
    }
    if (Is<Number>(obj)) {
        return obj;
    }
    if (Is<Boolean>(obj)) {
        return obj;
    }
    if (Is<Symbol>(obj)) {
        return obj;
    }
    if (Is<Cell>(obj)) {
        auto c = As<Cell>(obj);
        auto f = c->GetFirst();
        if (!f) {
            throw RuntimeError("hz");
        }
        if (Is<Symbol>(f)) {
            auto op = As<Symbol>(f)->GetName();
            if (op == "+") {
                return Plus(c->GetSecond());
            }
            if (op == "-") {
                return Minus(c->GetSecond());
            }
            if (op == "*") {
                return Multiply(c->GetSecond());
            }
            if (op == "/") {
                return Divide(c->GetSecond());
            }
            if (op == "min") {
                return Min(c->GetSecond());
            }
            if (op == "max") {
                return Max(c->GetSecond());
            }
            if (op == "abs") {
                return Abs(c->GetSecond());
            }
            if (op == ">") {
                return Greater(c->GetSecond());
            }
            if (op == "=") {
                return Equal(c->GetSecond());
            }
            if (op == "<") {
                return Less(c->GetSecond());
            }
            if (op == ">=") {
                return GreaterEqual(c->GetSecond());
            }
            if (op == "<=") {
                return LessEqual(c->GetSecond());
            }
            if (op == "number?") {
                return IsNumber(c->GetSecond());
            }
            if (op == "boolean?") {
                return IsBoolean(c->GetSecond());
            }
            if (op == "not") {
                return Not(c->GetSecond());
            }
            if (op == "and") {
                return And(c->GetSecond());
            }
            if (op == "or") {
                return Or(c->GetSecond());
            }
            if (op == "and") {
                return And(c->GetSecond());
            }
            if (op == "or") {
                return Or(c->GetSecond());
            }
            if (op == "pair?") {
                return IsPair(c->GetSecond());
            }
            if (op == "null?") {
                return IsNull(c->GetSecond());
            }
            if (op == "list?") {
                return IsList(c->GetSecond());
            }
            if (op == "cons") {
                return Cons(c->GetSecond());
            }
            if (op == "car") {
                return Car(c->GetSecond());
            }
            if (op == "cdr") {
                return Cdr(c->GetSecond());
            }
            if (op == "list") {
                return List(c->GetSecond());
            }
            if (op == "list-ref") {
                return ListRef(c->GetSecond());
            }
            if (op == "list-tail") {
                return ListTail(c->GetSecond());
            }
            if (op == "quote") {
                return Quote(c->GetSecond());
            }
            throw NameError("hz");
        }
        throw RuntimeError("hz");
    }
}

std::string Write(std::shared_ptr<Object> obj) {
    if (!obj) {
        return "()";
    }
    if (Is<Number>(obj)) {
        return std::to_string(As<Number>(obj)->GetValue());
    }
    if (Is<Boolean>(obj)) {
        return As<Boolean>(obj)->GetValue() ? "#t" : "#f";
    }
    if (Is<Symbol>(obj)) {
        return As<Symbol>(obj)->GetName();
    }
    if (Is<Cell>(obj)) {
        std::string res = "(";
        while (Is<Cell>(obj)) {
            auto c = As<Cell>(obj);
            res += Write(c->GetFirst());
            obj = c->GetSecond();
            if (Is<Cell>(obj)) {
                res += " ";
            }
        }
        if (obj) {
            res += " . " + Write(obj);
        }
        return res + ")";
    }
    throw RuntimeError("hz");
}

std::string Interpreter::Run(const std::string& s) {
    std::stringstream ss(s);
    Tokenizer tokenizer(&ss);
    auto obj = Read(&tokenizer);
    if (!tokenizer.IsEnd()) {
        throw SyntaxError("hz");
    }
    return Write(Calc(obj));
}
