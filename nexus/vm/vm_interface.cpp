#include "vm_interface.hpp"
#include <iostream>

namespace nx::vm {

VMInterface::VMInterface(State& state) 
    : _state(state)
    , _vm(state)
    , _debugMode(false) {
}

Object VMInterface::execute(const ASTNode* node) {
    if (_debugMode) {
        std::cout << "=== Compiling AST ===" << std::endl;
    }
    
    // 编译AST为字节码
    Bytecode bytecode = _compiler.compile(node);
    const auto& constants = _compiler.getConstants();
    const auto& variables = _compiler.getVariables();
    
    if (_debugMode) {
        _compiler.printBytecode(bytecode);
        std::cout << "\n=== Executing Bytecode ===" << std::endl;
    }
    
    // 执行字节码
    VMStatus status = _vm.execute(bytecode, constants, variables);
    
    if (status != VMStatus::SUCCESS) {
        if (_debugMode) {
            std::cout << "Execution failed with status: " << static_cast<int>(status) << std::endl;
            std::cout << "Error: " << getLastError() << std::endl;
        }
        _lastResult = Object(); // 返回nil
    } else {
        _lastResult = _vm.getTop();
        
        if (_debugMode) {
            std::cout << "Execution successful." << std::endl;
            std::cout << "Result: <object>" << std::endl; // 需要实现Object的打印
            _vm.printStack();
        }
    }
    
    return _lastResult;
}

Bytecode VMInterface::compile(const ASTNode* node) {
    return _compiler.compile(node);
}

Object VMInterface::executeBytecode(const Bytecode& bytecode,
                                   const std::vector<Constant>& constants,
                                   const std::vector<std::string>& variables) {
    if (_debugMode) {
        std::cout << "=== Executing Precompiled Bytecode ===" << std::endl;
    }
    
    VMStatus status = _vm.execute(bytecode, constants, variables);
    
    if (status != VMStatus::SUCCESS) {
        if (_debugMode) {
            std::cout << "Execution failed with status: " << static_cast<int>(status) << std::endl;
            std::cout << "Error: " << getLastError() << std::endl;
        }
        _lastResult = Object();
    } else {
        _lastResult = _vm.getTop();
        
        if (_debugMode) {
            std::cout << "Execution successful." << std::endl;
            _vm.printStack();
        }
    }
    
    return _lastResult;
}

std::string VMInterface::getLastError() const {
    if (!_vm.hasError()) {
        return "No error";
    }
    
    const VMError& error = _vm.getLastError();
    std::string message = "VM Error at instruction " + 
                         std::to_string(error.instructionPointer) + 
                         ": " + error.message;
    
    switch (error.status) {
        case VMStatus::SUCCESS:
            message += " (Success)";
            break;
        case VMStatus::RUNTIME_ERROR:
            message += " (Runtime Error)";
            break;
        case VMStatus::STACK_OVERFLOW:
            message += " (Stack Overflow)";
            break;
        case VMStatus::STACK_UNDERFLOW:
            message += " (Stack Underflow)";
            break;
        case VMStatus::INVALID_INSTRUCTION:
            message += " (Invalid Instruction)";
            break;
        case VMStatus::DIVISION_BY_ZERO:
            message += " (Division by Zero)";
            break;
        case VMStatus::INDEX_OUT_OF_BOUNDS:
            message += " (Index Out of Bounds)";
            break;
        case VMStatus::UNKNOWN_FUNCTION:
            message += " (Unknown Function)";
            break;
        case VMStatus::TYPE_ERROR:
            message += " (Type Error)";
            break;
        default:
            message += " (Unknown Error)";
            break;
    }
    
    return message;
}

void VMInterface::clearErrors() {
    _vm.clearErrors();
}

void VMInterface::printDebugInfo() const {
    std::cout << "=== VM Debug Info ===" << std::endl;
    std::cout << "Debug Mode: " << (_debugMode ? "Enabled" : "Disabled") << std::endl;
    std::cout << "Has Error: " << (_vm.hasError() ? "Yes" : "No") << std::endl;
    
    if (_vm.hasError()) {
        std::cout << "Last Error: " << getLastError() << std::endl;
    }
    
    std::cout << "Stack Size: " << _vm.getStackSize() << std::endl;
    _vm.printStack();
}

} // namespace nx::vm