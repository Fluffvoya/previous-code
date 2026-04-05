#include "modules/nexus-ast/lexer/lexer.hpp"
#include <print>
#include <vector>
#include <string>

using namespace nx;
using namespace std;

// 辅助函数：将Token类型转换为字符串
string tokenTypeToString(Token::Type type) {
    switch (type) {
        case Token::Type::UNKNOWN: return "UNKNOWN";
        case Token::Type::IDENT: return "IDENT";
        case Token::Type::CON_INT: return "CON_INT";
        case Token::Type::CON_FLOAT: return "CON_FLOAT";
        case Token::Type::CON_STRING: return "CON_STRING";
        case Token::Type::KW_TRUE: return "KW_TRUE";
        case Token::Type::KW_FALSE: return "KW_FALSE";
        case Token::Type::KW_NIL: return "KW_NIL";
        case Token::Type::KW_NOT: return "KW_NOT";
        case Token::Type::KW_AND: return "KW_AND";
        case Token::Type::KW_OR: return "KW_OR";
        case Token::Type::OP_PLUS: return "OP_PLUS";
        case Token::Type::OP_MINUS: return "OP_MINUS";
        case Token::Type::OP_ASTERISK: return "OP_ASTERISK";
        case Token::Type::OP_SLASH: return "OP_SLASH";
        case Token::Type::OP_POWER: return "OP_POWER";
        case Token::Type::OP_EQUAL: return "OP_EQUAL";
        case Token::Type::OP_NOT_EQUAL: return "OP_NOT_EQUAL";
        case Token::Type::OP_GREATER: return "OP_GREATER";
        case Token::Type::OP_GREATER_E: return "OP_GREATER_E";
        case Token::Type::OP_LESS: return "OP_LESS";
        case Token::Type::OP_LESS_E: return "OP_LESS_E";
        case Token::Type::OP_ASSIGN: return "OP_ASSIGN";
        case Token::Type::OP_DOT: return "OP_DOT";
        case Token::Type::OP_ARROW: return "OP_ARROW";
        case Token::Type::OP_PIPE: return "OP_PIPE";
        case Token::Type::OP_LPAREN: return "OP_LPAREN";
        case Token::Type::OP_RPAREN: return "OP_RPAREN";
        case Token::Type::OP_LBRACKET: return "OP_LBRACKET";
        case Token::Type::OP_RBRACKET: return "OP_RBRACKET";
        case Token::Type::OP_COMMA: return "OP_COMMA";
        case Token::Type::OP_QUES_MARK: return "OP_QUES_MARK";
        case Token::Type::END: return "END";
        default: return "INVALID";
    }
}

// 辅助函数：打印token列表
void printTokens(const vector<Token>& tokens, const string& testName) {
    println("\n=== 测试: {} ===", testName);
    println("输入: \"{}\"", testName);
    println("输出tokens:");
    
    for (size_t i = 0; i < tokens.size(); ++i) {
        const Token& token = tokens[i];
        println("  [{}] Type: {}, Literal: \"{}\"",
                i, tokenTypeToString(token.getType()), token.getLiteral());
    }
}

// 测试函数
void testBasicTokens() {
    printTokens(Lexer::lexerLine("+ - * / ^"), "基本运算符");
    printTokens(Lexer::lexerLine("== != > >= < <="), "比较运算符");
    printTokens(Lexer::lexerLine("( ) [ ] , . | = ?"), "标点符号");
}

void testNumbers() {
    printTokens(Lexer::lexerLine("123 456 789"), "整数");
    printTokens(Lexer::lexerLine("3.14 2.718 0.5"), "浮点数");
    printTokens(Lexer::lexerLine("42 .5"), "数字边界情况");
}

void testStrings() {
    printTokens(Lexer::lexerLine("\"hello world\""), "双引号字符串");
    printTokens(Lexer::lexerLine("\'single quote\'"), "单引号字符串");
    printTokens(Lexer::lexerLine("\"escape \\\"test\\\"\""), "转义字符");
}

void testIdentifiersAndKeywords() {
    printTokens(Lexer::lexerLine("variable_name _private"), "标识符");
    printTokens(Lexer::lexerLine("true false nil"), "布尔和空值关键字");
    printTokens(Lexer::lexerLine("and or not"), "逻辑运算符关键字");
    printTokens(Lexer::lexerLine("if while function"), "普通标识符");
}

void testComplexExpressions() {
    printTokens(Lexer::lexerLine("x = 10 + 20.5"), "赋值表达式");
    printTokens(Lexer::lexerLine("result = (a + b) * c"), "复杂表达式");
    printTokens(Lexer::lexerLine("name == \"John\" and age >= 18"), "逻辑表达式");
}

void testEdgeCases() {
    printTokens(Lexer::lexerLine(""), "空字符串");
    printTokens(Lexer::lexerLine("   "), "空白字符");
    printTokens(Lexer::lexerLine("# this is a comment"), "注释");
    printTokens(Lexer::lexerLine("variable # comment after code"), "代码后注释");
    printTokens(Lexer::lexerLine("@$%"), "未知字符");
    printTokens(Lexer::lexerLine("code @#$ more"), "代码中的未知字符");
}

void testArrowOperator() {
    printTokens(Lexer::lexerLine("obj->method"), "箭头运算符");
    printTokens(Lexer::lexerLine("a->b->c"), "连续箭头");
}

int main() {
    println("Lexer::lexerLine 函数测试程序");
    println("============================");
    
    try {
        testBasicTokens();
        testNumbers();
        testStrings();
        testIdentifiersAndKeywords();
        testComplexExpressions();
        testEdgeCases();
        testArrowOperator();
        
        println("\n============================");
        println("所有测试完成！");
        
    } catch (const exception& e) {
        println("测试过程中发生错误: {}", e.what());
        return 1;
    }
    
    return 0;
}