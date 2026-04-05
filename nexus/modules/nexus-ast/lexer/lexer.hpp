#ifndef NEXUS_LEXER_HPP
#define NEXUS_LEXER_HPP

#include "token.hpp"
#include <string_view>
#include <vector>

namespace nx {
class Lexer {
  public:
    Lexer(std::string_view code);
    static std::vector<Token> lexerLine(std::string_view line);
  private:
};
} // namespace nx

#endif // NEXUS_LEXER_HPP
