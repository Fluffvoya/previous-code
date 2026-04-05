#include "compiler.hpp"
#include <iostream>
#include <sstream>

namespace nx::vm {

Compiler::Compiler() { reset(); }

void Compiler::reset() {
    _bytecode.clear();
    _constants.clear();
    _variables.clear();
    _variableMap.clear();
}

Bytecode Compiler::compile(const ASTNode *node) {
    reset();
    if (!node) {
        emitInstruction(OpCode::HALT);
        return _bytecode;
    }

    // 根据节点类型进行编译
    switch (node->getType()) {
    case ASTNode::Type::CONSTANT:
        compileConstant(node);
        break;
    case ASTNode::Type::LIST:
        compileList(node);
        break;
    case ASTNode::Type::IDENT:
        compileIdent(node);
        break;
    case ASTNode::Type::FUNCTION:
        compileFunction(node);
        break;
    case ASTNode::Type::INDEX:
        compileIndex(node);
        break;
    case ASTNode::Type::PREFIX:
        compilePrefix(node);
        break;
    case ASTNode::Type::BINARY:
        compileBinary(node);
        break;
    default:
        // 未知节点类型，加载nil
        emitInstruction(OpCode::LOAD_NIL);
        break;
    }

    emitInstruction(OpCode::HALT);
    return _bytecode;
}

void Compiler::compileConstant(const ASTNode *node) {
    const Token &token = node->getToken();

    switch (token.getType()) {
    case Token::Type::INTEGER: {
        int64_t value = std::stoll(std::string(token.getLiteral()));
        uint32_t constIndex = addConstant(Constant(value));
        emitInstruction(OpCode::LOAD_CONST, constIndex);
        break;
    }
    case Token::Type::DECIMAL: {
        double value = std::stod(std::string(token.getLiteral()));
        uint32_t constIndex = addConstant(Constant(value));
        emitInstruction(OpCode::LOAD_CONST, constIndex);
        break;
    }
    case Token::Type::STRING: {
        uint32_t constIndex =
            addConstant(Constant(std::string(token.getLiteral())));
        emitInstruction(OpCode::LOAD_CONST, constIndex);
        break;
    }
    case Token::Type::TRUE_V:
        emitInstruction(OpCode::LOAD_TRUE);
        break;
    case Token::Type::FALSE_V:
        emitInstruction(OpCode::LOAD_FALSE);
        break;
    case Token::Type::NIL:
        emitInstruction(OpCode::LOAD_NIL);
        break;
    default:
        emitInstruction(OpCode::LOAD_NIL);
        break;
    }
}

void Compiler::compileList(const ASTNode *node) {
    const auto &elements = node->getNodes();

    // 创建列表
    emitInstruction(OpCode::CREATE_LIST,
                    static_cast<uint32_t>(elements.size()));

    // 编译列表元素
    for (const auto &element : elements) {
        compile(element);
    }
}

void Compiler::compileIdent(const ASTNode *node) {
    const std::string varName = std::string(node->getToken().getLiteral());
    int32_t varIndex = findVariable(varName);

    if (varIndex >= 0) {
        emitInstruction(OpCode::LOAD_VAR, static_cast<uint32_t>(varIndex));
    } else {
        // 变量未定义，加载nil
        emitInstruction(OpCode::LOAD_NIL);
    }
}

void Compiler::compileFunction(const ASTNode *node) {
    // 函数调用
    const auto &args = node->getNodes();

    // 编译参数（从右到左压栈）
    for (auto it = args.rbegin(); it != args.rend(); ++it) {
        compile(*it);
    }

    // 发送函数调用指令
    const std::string funcName = std::string(node->getToken().getLiteral());
    uint32_t varIndex = addVariable(funcName);
    emitInstruction(OpCode::CALL, varIndex);
}

void Compiler::compileIndex(const ASTNode *node) {
    const auto &elements = node->getNodes();
    if (elements.size() >= 2) {
        // 编译容器对象
        compile(elements[0]);
        // 编译索引
        compile(elements[1]);
        // 执行索引访问
        emitInstruction(OpCode::INDEX);
    }
}

void Compiler::compilePrefix(const ASTNode *node) {
    const auto &elements = node->getNodes();
    if (elements.empty())
        return;

    const Token &opToken = node->getToken();

    // 编译操作数
    compile(elements[0]);

    // 根据操作符类型生成指令
    switch (opToken.getType()) {
    case Token::Type::MINUS:
        emitInstruction(OpCode::NEG);
        break;
    case Token::Type::NOT:
        emitInstruction(OpCode::NOT);
        break;
    default:
        break;
    }
}

void Compiler::compileBinary(const ASTNode *node) {
    const auto &elements = node->getNodes();
    if (elements.size() < 2)
        return;

    // 编译左操作数
    compile(elements[0]);
    // 编译右操作数
    compile(elements[1]);

    // 根据操作符类型生成指令
    const Token &opToken = node->getToken();
    switch (opToken.getType()) {
    case Token::Type::PLUS:
        emitInstruction(OpCode::ADD);
        break;
    case Token::Type::MINUS:
        emitInstruction(OpCode::SUB);
        break;
    case Token::Type::ASTERISK:
        emitInstruction(OpCode::MUL);
        break;
    case Token::Type::SLASH:
        emitInstruction(OpCode::DIV);
        break;
    case Token::Type::POWER:
        emitInstruction(OpCode::POW);
        break;
    case Token::Type::EQUAL:
        emitInstruction(OpCode::EQ);
        break;
    case Token::Type::NOT_EQUAL:
        emitInstruction(OpCode::NEQ);
        break;
    case Token::Type::GREATER:
        emitInstruction(OpCode::GT);
        break;
    case Token::Type::GREATER_E:
        emitInstruction(OpCode::GTE);
        break;
    case Token::Type::LESS:
        emitInstruction(OpCode::LT);
        break;
    case Token::Type::LESS_E:
        emitInstruction(OpCode::LTE);
        break;
    case Token::Type::AND:
        emitInstruction(OpCode::AND);
        break;
    case Token::Type::OR:
        emitInstruction(OpCode::OR);
        break;
    default:
        break;
    }
}

void Compiler::emitInstruction(OpCode opcode, uint32_t operand) {
    _bytecode.emplace_back(opcode, operand);
}

uint32_t Compiler::addConstant(const Constant &constant) {
    _constants.push_back(constant);
    return static_cast<uint32_t>(_constants.size() - 1);
}

uint32_t Compiler::addVariable(const std::string &name) {
    auto it = _variableMap.find(name);
    if (it != _variableMap.end()) {
        return it->second;
    }

    uint32_t index = static_cast<uint32_t>(_variables.size());
    _variables.push_back(name);
    _variableMap[name] = index;
    return index;
}

int32_t Compiler::findVariable(const std::string &name) const {
    auto it = _variableMap.find(name);
    if (it != _variableMap.end()) {
        return static_cast<int32_t>(it->second);
    }
    return -1;
}

uint32_t Compiler::emitJump(OpCode opcode) {
    emitInstruction(opcode, 0); // 占位符
    return static_cast<uint32_t>(_bytecode.size() - 1);
}

void Compiler::patchJump(uint32_t jumpAddr) {
    if (jumpAddr < _bytecode.size()) {
        _bytecode[jumpAddr].operand = static_cast<uint32_t>(_bytecode.size());
    }
}

void Compiler::printBytecode(const Bytecode &bytecode) const {
    std::cout << "=== Bytecode ===" << std::endl;
    for (size_t i = 0; i < bytecode.size(); ++i) {
        const auto &instr = bytecode[i];
        std::cout << i << ": " << getInstructionName(instr.opcode);
        if (instr.operand != 0) {
            std::cout << " " << instr.operand;
        }
        std::cout << std::endl;
    }

    std::cout << "\n=== Constants ===" << std::endl;
    for (size_t i = 0; i < _constants.size(); ++i) {
        const auto &constant = _constants[i];
        std::cout << i << ": ";
        switch (constant.type) {
        case Constant::Type::INTEGER:
            std::cout << constant.intValue;
            break;
        case Constant::Type::DECIMAL:
            std::cout << constant.decimalValue;
            break;
        case Constant::Type::STRING:
            std::cout << "\"" << constant.stringValue << "\"";
            break;
        case Constant::Type::BOOLEAN:
            std::cout << (constant.boolValue ? "true" : "false");
            break;
        case Constant::Type::NIL:
            std::cout << "nil";
            break;
        }
        std::cout << std::endl;
    }

    std::cout << "\n=== Variables ===" << std::endl;
    for (size_t i = 0; i < _variables.size(); ++i) {
        std::cout << i << ": " << _variables[i] << std::endl;
    }
}

} // namespace nx::vm