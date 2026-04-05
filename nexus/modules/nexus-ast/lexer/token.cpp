#include "token.hpp"

namespace nx {
Token::Token() = default;

Token::Token(Token::Type type, std::string_view literal)
    : _type(type), _literal(literal) {}

Token::Token(const Token &token) {
    if (&token == this) {
        return;
    }
    _type = token._type;
    _literal = token._literal;
}

Token &Token::operator=(const Token &token) {
    if (&token == this) {
        return *this;
    }
    _type = token._type;
    _literal = token._literal;
    return *this;
}

std::string_view Token::getLiteral() const { return _literal; }

Token::Type Token::getType() const { return _type; }
bool Token::match(Token::Type type) const { return _type == type; }
bool Token::isEnd() const { return _type == Type::END; }
bool Token::isNotEnd() const { return !isEnd(); }
} // namespace nx