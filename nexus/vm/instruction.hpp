#ifndef NEXUS_INSTRUCTION_HPP
#define NEXUS_INSTRUCTION_HPP

#include <cstdint>
#include <vector>

namespace nx::vm {

// 字节码指令类型
enum class OpCode : uint8_t {
    // 常量操作
    LOAD_CONST,      // 加载常量到栈顶
    LOAD_INT,        // 加载整数常量
    LOAD_DECIMAL,    // 加载小数常量
    LOAD_STRING,     // 加载字符串常量
    LOAD_TRUE,       // 加载true
    LOAD_FALSE,      // 加载false
    LOAD_NIL,        // 加载nil
    
    // 变量操作
    LOAD_VAR,        // 加载变量值到栈顶
    STORE_VAR,       // 将栈顶值存储到变量
    
    // 栈操作
    POP,             // 弹出栈顶值
    DUP,             // 复制栈顶值
    
    // 算术运算
    ADD,             // 加法
    SUB,             // 减法
    MUL,             // 乘法
    DIV,             // 除法
    POW,             // 幂运算
    NEG,             // 取负
    
    // 比较运算
    EQ,              // 等于
    NEQ,             // 不等于
    GT,              // 大于
    GTE,             // 大于等于
    LT,              // 小于
    LTE,             // 小于等于
    
    // 逻辑运算
    AND,             // 逻辑与
    OR,              // 逻辑或
    NOT,             // 逻辑非
    
    // 列表操作
    CREATE_LIST,     // 创建列表
    INDEX,           // 索引访问
    SET_INDEX,       // 索引赋值
    
    // 函数操作
    CALL,            // 函数调用
    RETURN,          // 函数返回
    
    // 控制流
    JUMP,            // 无条件跳转
    JUMP_IF_FALSE,   // 条件跳转（如果为假）
    JUMP_IF_TRUE,    // 条件跳转（如果为真）
    
    // 其他
    HALT,            // 停止执行
};

// 指令结构
struct Instruction {
    OpCode opcode;
    uint32_t operand;  // 操作数，可以是常量索引、变量索引、跳转地址等
    
    Instruction(OpCode op, uint32_t opnd = 0) : opcode(op), operand(opnd) {}
};

// 字节码程序
using Bytecode = std::vector<Instruction>;

// 获取指令名称
const char* getInstructionName(OpCode opcode);

} // namespace nx::vm

#endif // NEXUS_INSTRUCTION_HPP