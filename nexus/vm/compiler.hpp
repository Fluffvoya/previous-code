#ifndef NEXUS_COMPILER_HPP
#define NEXUS_COMPILER_HPP

#include "instruction.hpp"
#include "../parser/node.hpp"
#include "../lexer/token.hpp"
#include <string>
#include <unordered_map>
#include <vector>

namespace nx::vm {

// 常量池中的值
struct Constant {
    enum class Type {
        INTEGER,
        DECIMAL,
        STRING,
        BOOLEAN,
        NIL
    };
    
    Type type;
    std::string stringValue;
    union {
        int64_t intValue;
        double decimalValue;
        bool boolValue;
    };
    
    Constant() : type(Type::NIL) {}
    explicit Constant(int64_t val) : type(Type::INTEGER), intValue(val) {}
    explicit Constant(double val) : type(Type::DECIMAL), decimalValue(val) {}
    explicit Constant(const std::string& val) : type(Type::STRING), stringValue(val) {}
    explicit Constant(bool val) : type(Type::BOOLEAN), boolValue(val) {}
};

// 字节码编译器
class Compiler {
public:
    Compiler();
    ~Compiler() = default;
    
    // 编译AST节点为字节码
    Bytecode compile(const ASTNode* node);
    
    // 获取常量池
    const std::vector<Constant>& getConstants() const { return _constants; }
    
    // 获取变量表
    const std::vector<std::string>& getVariables() const { return _variables; }
    
    // 清空编译器状态
    void reset();
    
    // 调试：打印字节码
    void printBytecode(const Bytecode& bytecode) const;

private:
    // 编译不同类型的节点
    void compileConstant(const ASTNode* node);
    void compileList(const ASTNode* node);
    void compileIdent(const ASTNode* node);
    void compileFunction(const ASTNode* node);
    void compileIndex(const ASTNode* node);
    void compilePrefix(const ASTNode* node);
    void compileBinary(const ASTNode* node);
    
    // 添加指令
    void emitInstruction(OpCode opcode, uint32_t operand = 0);
    
    // 添加常量到常量池，返回索引
    uint32_t addConstant(const Constant& constant);
    
    // 添加变量到变量表，返回索引
    uint32_t addVariable(const std::string& name);
    
    // 查找变量索引
    int32_t findVariable(const std::string& name) const;
    
    // 生成跳转占位符
    uint32_t emitJump(OpCode opcode);
    
    // 修补跳转地址
    void patchJump(uint32_t jumpAddr);

private:
    Bytecode _bytecode;
    std::vector<Constant> _constants;
    std::vector<std::string> _variables;
    std::unordered_map<std::string, uint32_t> _variableMap;
};

} // namespace nx::vm

#endif // NEXUS_COMPILER_HPP