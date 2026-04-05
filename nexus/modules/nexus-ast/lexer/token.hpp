#ifndef NEXUS_TOKEN_HPP
#define NEXUS_TOKEN_HPP

#include <string>
#include <string_view>

namespace nx {
class Token {
  public:
    enum class Type {
        UNKNOWN = 0,
        IDENT,
        CON_INT,
        CON_FLOAT,
        CON_STRING,
        KW_TRUE,  // true
        KW_FALSE, // false
        KW_NIL,   // NIL
        KW_NOT,    // not
        KW_AND,    // and
        KW_OR,     // or

        OP_PLUS,     // +
        OP_MINUS,    // -
        OP_ASTERISK, // *
        OP_SLASH,    // /
        OP_POWER,    // ^

        OP_EQUAL,     // ==
        OP_NOT_EQUAL, // !=
        OP_GREATER,   // >
        OP_GREATER_E, // >=
        OP_LESS,      // <
        OP_LESS_E,    // <=

        OP_ASSIGN, // =

        OP_DOT,       // .
        OP_ARROW,     // ->
        OP_PIPE,      // |
        OP_LPAREN,    // (
        OP_RPAREN,    // )
        OP_LBRACKET,  // [
        OP_RBRACKET,  // ]
        OP_COMMA,     // ,
        OP_QUES_MARK, // ?

        END,
    };

    Token();

    Token(Type type, std::string_view literal);

    Token(const Token &token);

    Token &operator=(const Token &token);

    std::string_view getLiteral() const;

    Type getType() const;
    bool match(Type type) const;
    bool isEnd() const;
    bool isNotEnd() const;

  private:
    Type _type{Type::UNKNOWN};
    std::string_view _literal{};
};
} // namespace nx

#endif // NEXUS_TOKEN_HPP
