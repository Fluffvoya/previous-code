#ifndef NEXUS_VM_HPP
#define NEXUS_VM_HPP

#include "instruction.hpp"
#include "compiler.hpp"
#include "../state/state.hpp"
#include "../types/object.hpp"
#include <vector>
#include <stack>

namespace nx::vm {

// 虚拟机执行状态
enum class VMStatus {
    SUCCESS,
    RUNTIME_ERROR,
    STACK_OVERFLOW,
    STACK_UNDERFLOW,
    INVALID_INSTRUCTION,
    DIVISION_BY_ZERO,
    INDEX_OUT_OF_BOUNDS,
    UNKNOWN_FUNCTION,
    TYPE_ERROR
};

// 虚拟机错误信息
struct VMError {
    VMStatus status;
    std::string message;
    size_t instructionPointer;
    
    VMError(VMStatus s, const std::string& msg, size_t ip)
        : status(s), message(msg), instructionPointer(ip) {}
};

// 栈式虚拟机
class VM {
public:
    VM(State& state);
    ~VM() = default;
    
    // 执行字节码
    VMStatus execute(const Bytecode& bytecode, 
                    const std::vector<Constant>& constants,
                    const std::vector<std::string>& variables);
    
    // 执行单个指令
    VMStatus step();
    
    // 重置虚拟机状态
    void reset();
    
    // 获取栈顶值
    Object getTop() const;
    
    // 检查是否有错误
    bool hasError() const { return !_errors.empty(); }
    
    // 获取最后的错误
    const VMError& getLastError() const { return _errors.back(); }
    
    // 获取所有错误
    const std::vector<VMError>& getErrors() const { return _errors; }
    
    // 清空错误
    void clearErrors() { _errors.clear(); }
    
    // 调试：打印栈状态
    void printStack() const;
    
    // 调试：打印当前指令
    void printCurrentInstruction() const;

private:
    // 指令执行函数
    VMStatus executeLoadConst(const Instruction& instr);
    VMStatus executeLoadVar(const Instruction& instr);
    VMStatus executeStoreVar(const Instruction& instr);
    VMStatus executePop(const Instruction& instr);
    VMStatus executeDup(const Instruction& instr);
    VMStatus executeAdd(const Instruction& instr);
    VMStatus executeSub(const Instruction& instr);
    VMStatus executeMul(const Instruction& instr);
    VMStatus executeDiv(const Instruction& instr);
    VMStatus executePow(const Instruction& instr);
    VMStatus executeNeg(const Instruction& instr);
    VMStatus executeEq(const Instruction& instr);
    VMStatus executeNeq(const Instruction& instr);
    VMStatus executeGt(const Instruction& instr);
    VMStatus executeGte(const Instruction& instr);
    VMStatus executeLt(const Instruction& instr);
    VMStatus executeLte(const Instruction& instr);
    VMStatus executeAnd(const Instruction& instr);
    VMStatus executeOr(const Instruction& instr);
    VMStatus executeNot(const Instruction& instr);
    VMStatus executeCreateList(const Instruction& instr);
    VMStatus executeIndex(const Instruction& instr);
    VMStatus executeSetIndex(const Instruction& instr);
    VMStatus executeCall(const Instruction& instr);
    VMStatus executeReturn(const Instruction& instr);
    VMStatus executeJump(const Instruction& instr);
    VMStatus executeJumpIfFalse(const Instruction& instr);
    VMStatus executeJumpIfTrue(const Instruction& instr);
    VMStatus executeHalt(const Instruction& instr);
    
    // 栈操作辅助函数
    void push(const Object& obj);
    Object pop();
    Object peek(size_t offset = 0) const;
    bool isStackEmpty() const { return _stack.empty(); }
    
    // 类型检查和转换
    bool isNumeric(const Object& obj) const;
    bool isBoolean(const Object& obj) const;
    Object toBoolean(const Object& obj) const;
    
    // 算术运算
    Object add(const Object& left, const Object& right);
    Object subtract(const Object& left, const Object& right);
    Object multiply(const Object& left, const Object& right);
    Object divide(const Object& left, const Object& right);
    Object power(const Object& left, const Object& right);
    Object negate(const Object& obj);
    
    // 比较运算
    Object equal(const Object& left, const Object& right);
    Object notEqual(const Object& left, const Object& right);
    Object greaterThan(const Object& left, const Object& right);
    Object greaterEqual(const Object& left, const Object& right);
    Object lessThan(const Object& left, const Object& right);
    Object lessEqual(const Object& left, const Object& right);
    
    // 逻辑运算
    Object logicalAnd(const Object& left, const Object& right);
    Object logicalOr(const Object& left, const Object& right);
    Object logicalNot(const Object& obj);
    
    // 错误处理
    void reportError(VMStatus status, const std::string& message);

private:
    State& _state;                                    // 运行时状态
    const Bytecode* _bytecode;                        // 字节码
    const std::vector<Constant>* _constants;          // 常量池
    const std::vector<std::string>* _variables;       // 变量表
    
    size_t _instructionPointer;                        // 指令指针
    std::stack<Object> _stack;                        // 执行栈
    std::vector<VMError> _errors;                     // 错误列表
    
    static constexpr size_t MAX_STACK_SIZE = 1024;    // 最大栈大小
};

} // namespace nx::vm

#endif // NEXUS_VM_HPP
