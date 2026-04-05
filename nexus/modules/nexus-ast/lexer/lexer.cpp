#include "lexer.hpp"
namespace nx {
Lexer::Lexer(std::string_view code) {}

std::vector<Token> Lexer::lexerLine(std::string_view line) {
    std::vector<Token> tokens;
    size_t i = 0;

    auto addToken = [&](Token::Type type, std::string_view lit) {
        tokens.emplace_back(type, lit);
    };

    while (i < line.size()) {
        char c = line[i];

        // 跳过空白
        if (std::isspace(static_cast<unsigned char>(c))) {
            ++i;
            continue;
        }

        // 注释直接跳出
        if (c == '#')
            break;

        // 数字：整数或小数
        if (std::isdigit(static_cast<unsigned char>(c))) {
            size_t start = i;
            while (i < line.size() &&
                   std::isdigit(static_cast<unsigned char>(line[i])))
                ++i;

            bool isFloat = false;
            if (i < line.size() && line[i] == '.') {
                isFloat = true;
                ++i; // 吃掉小数点
                while (i < line.size() &&
                       std::isdigit(static_cast<unsigned char>(line[i])))
                    ++i;
            }

            addToken(isFloat ? Token::Type::CON_FLOAT : Token::Type::CON_INT,
                     line.substr(start, i - start));
            continue;
        }

        // 字符串（单引号或双引号）
        if (c == '"' || c == '\'') {
            char quote = c;
            size_t start = i++;
            while (i < line.size() && line[i] != quote) {
                if (line[i] == '\\' && i + 1 < line.size())
                    i += 2;
                else
                    ++i;
            }
            if (i < line.size())
                ++i; // 吃掉结尾引号
            addToken(Token::Type::CON_STRING, line.substr(start, i - start));
            continue;
        }

        // 标识符或关键字
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            size_t start = i;
            while (i < line.size() &&
                   (std::isalnum(static_cast<unsigned char>(line[i])) ||
                    line[i] == '_'))
                ++i;
            std::string_view lit = line.substr(start, i - start);
            if (lit == "and")
                addToken(Token::Type::KW_AND, lit);
            else if (lit == "or")
                addToken(Token::Type::KW_OR, lit);
            else if (lit == "not")
                addToken(Token::Type::KW_NOT, lit);
            else if (lit == "true")
                addToken(Token::Type::KW_TRUE, lit);
            else if (lit == "false")
                addToken(Token::Type::KW_FALSE, lit);
            else if (lit == "nil")
                addToken(Token::Type::KW_NIL, lit);
            else
                addToken(Token::Type::IDENT, lit);
            continue;
        }

        // 双字符运算符
        if (i + 1 < line.size()) {
            std::string_view two = line.substr(i, 2);
            if (two == "==") {
                addToken(Token::Type::OP_EQUAL, two);
                i += 2;
                continue;
            }
            if (two == "!=") {
                addToken(Token::Type::OP_NOT_EQUAL, two);
                i += 2;
                continue;
            }
            if (two == ">=") {
                addToken(Token::Type::OP_GREATER_E, two);
                i += 2;
                continue;
            }
            if (two == "<=") {
                addToken(Token::Type::OP_LESS_E, two);
                i += 2;
                continue;
            }
            if (two == "->") {
                addToken(Token::Type::OP_ARROW, two);
                i += 2;
                continue;
            }
        }

        // 单字符运算符/符号
        switch (c) {
        case '+':
            addToken(Token::Type::OP_PLUS, line.substr(i, 1));
            break;
        case '-':
            addToken(Token::Type::OP_MINUS, line.substr(i, 1));
            break;
        case '*':
            addToken(Token::Type::OP_ASTERISK, line.substr(i, 1));
            break;
        case '/':
            addToken(Token::Type::OP_SLASH, line.substr(i, 1));
            break;
        case '^':
            addToken(Token::Type::OP_POWER, line.substr(i, 1));
            break;
        case '>':
            addToken(Token::Type::OP_GREATER, line.substr(i, 1));
            break;
        case '<':
            addToken(Token::Type::OP_LESS, line.substr(i, 1));
            break;
        case '(':
            addToken(Token::Type::OP_LPAREN, line.substr(i, 1));
            break;
        case ')':
            addToken(Token::Type::OP_RPAREN, line.substr(i, 1));
            break;
        case '[':
            addToken(Token::Type::OP_LBRACKET, line.substr(i, 1));
            break;
        case ']':
            addToken(Token::Type::OP_RBRACKET, line.substr(i, 1));
            break;
        case ',':
            addToken(Token::Type::OP_COMMA, line.substr(i, 1));
            break;
        case '.':
            addToken(Token::Type::OP_DOT, line.substr(i, 1));
            break;
        case '|':
            addToken(Token::Type::OP_PIPE, line.substr(i, 1));
            break;
        case '=':
            addToken(Token::Type::OP_ASSIGN, line.substr(i, 1));
            break;
        case '?':
            addToken(Token::Type::OP_QUES_MARK, line.substr(i, 1));
            break;
        default:
            addToken(Token::Type::UNKNOWN, line.substr(i, 1));
            break;
        }
        ++i;
    }

    addToken(Token::Type::END, "");
    return tokens;
}
} // namespace nx