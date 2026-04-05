#ifndef NEXUS_VM_INTERFACE_HPP
#define NEXUS_VM_INTERFACE_HPP

#include "vm.hpp"
#include "compiler.hpp"
#include "../parser/node.hpp"
#include "../state/state.hpp"

namespace nx::vm {

// VM接口类，提供简化的API
class VMInterface {
public:
    explicit VMInterface(State& state);
    ~VMInterface() = default;
    
    // 编译并执行AST节点
    Object execute(const ASTNode* node);
    
    // 只编译AST节点，返回字节码（用于调试）
    Bytecode compile(const ASTNode* node);
    
    // 执行已编译的字节码
    Object executeBytecode(const Bytecode& bytecode,
                          const std::vector<Constant>& constants,
                          const std::vector<std::string>& variables);
    
    // 获取最后的执行结果
    Object getLastResult() const { return _lastResult; }
    
    // 检查是否有错误
    bool hasError() const { return _vm.hasError(); }
    
    // 获取错误信息
    std::string getLastError() const;
    
    // 清空错误状态
    void clearErrors();
    
    // 启用调试模式
    void setDebugMode(bool enabled) { _debugMode = enabled; }
    
    // 打印调试信息
    void printDebugInfo() const;

private:
    State& _state;
    Compiler _compiler;
    VM _vm;
    Object _lastResult;
    bool _debugMode;
};

} // namespace nx::vm

#endif // NEXUS_VM_INTERFACE_HPP