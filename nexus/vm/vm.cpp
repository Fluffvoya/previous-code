
#include "vm.hpp"
#include "../types/list.hpp"
#include "../types/string.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace nx::vm {

VM::VM(State &state)
    : _state(state), _bytecode(nullptr), _constants(nullptr),
      _variables(nullptr), _instructionPointer(0) {}

void VM::reset() {
    _instructionPointer = 0;
    while (!_stack.empty()) {
        _stack.top().release();
        _stack.pop();
    }
    _errors.clear();
}

VMStatus VM::execute(const Bytecode &bytecode,
                     const std::vector<Constant> &constants,
                     const std::vector<std::string> &variables) {
    reset();

    _bytecode = &bytecode;
    _constants = &constants;
    _variables = &variables;

    while (_instructionPointer < bytecode.size()) {
        VMStatus status = step();
        if (status != VMStatus::SUCCESS) {
            return status;
        }
    }

    return VMStatus::SUCCESS;
}

VMStatus VM::step() {
    if (!_bytecode || _instructionPointer >= _bytecode->size()) {
        return VMStatus::INVALID_INSTRUCTION;
    }

    const Instruction &instr = (*_bytecode)[_instructionPointer];

    switch (instr.opcode) {
    case OpCode::LOAD_CONST:
    case OpCode::LOAD_INT:
    case OpCode::LOAD_DECIMAL:
    case OpCode::LOAD_STRING:
    case OpCode::LOAD_TRUE:
    case OpCode::LOAD_FALSE:
    case OpCode::LOAD_NIL:
        return executeLoadConst(instr);

    case OpCode::LOAD_VAR:
        return executeLoadVar(instr);

    case OpCode::STORE_VAR:
        return executeStoreVar(instr);

    case OpCode::POP:
        return executePop(instr);

    case OpCode::DUP:
        return executeDup(instr);

    case OpCode::ADD:
        return executeAdd(instr);

    case OpCode::SUB:
        return executeSub(instr);

    case OpCode::MUL:
        return executeMul(instr);

    case OpCode::DIV:
        return executeDiv(instr);

    case OpCode::POW:
        return executePow(instr);

    case OpCode::NEG:
        return executeNeg(instr);

    case OpCode::EQ:
        return executeEq(instr);

    case OpCode::NEQ:
        return executeNeq(instr);

    case OpCode::GT:
        return executeGt(instr);

    case OpCode::GTE:
        return executeGte(instr);

    case OpCode::LT:
        return executeLt(instr);

    case OpCode::LTE:
        return executeLte(instr);

    case OpCode::AND:
        return executeAnd(instr);

    case OpCode::OR:
        return executeOr(instr);

    case OpCode::NOT:
        return executeNot(instr);

    case OpCode::CREATE_LIST:
        return executeCreateList(instr);

    case OpCode::INDEX:
        return executeIndex(instr);

    case OpCode::SET_INDEX:
        return executeSetIndex(instr);

    case OpCode::CALL:
        return executeCall(instr);

    case OpCode::RETURN:
        return executeReturn(instr);

    case OpCode::JUMP:
        return executeJump(instr);

    case OpCode::JUMP_IF_FALSE:
        return executeJumpIfFalse(instr);

    case OpCode::JUMP_IF_TRUE:
        return executeJumpIfTrue(instr);

    case OpCode::HALT:
        return executeHalt(instr);

    default:
        reportError(VMStatus::INVALID_INSTRUCTION,
                    "Unknown instruction: " +
                        std::string(getInstructionName(instr.opcode)));
        return VMStatus::INVALID_INSTRUCTION;
    }
}

Object VM::getTop() const {
    if (_stack.empty()) {
        return Object(); // 返回nil
    }
    return _stack.top();
}

void VM::printStack() const {
    std::cout << "=== Stack ===" << std::endl;
    std::stack<Object> temp = _stack;
    std::vector<Object> items;

    while (!temp.empty()) {
        items.push_back(temp.top());
        temp.pop();
    }

    for (size_t i = items.size(); i > 0; --i) {
        std::cout << i - 1 << ": ";
        // 这里需要实现Object的打印功能
        std::cout << "<object>" << std::endl;
    }
}

void VM::printCurrentInstruction() const {
    if (!_bytecode || _instructionPointer >= _bytecode->size()) {
        std::cout << "No current instruction" << std::endl;
        return;
    }

    const Instruction &instr = (*_bytecode)[_instructionPointer];
    std::cout << "IP: " << _instructionPointer << " "
              << getInstructionName(instr.opcode);
    if (instr.operand != 0) {
        std::cout << " " << instr.operand;
    }
    std::cout << std::endl;
}

VMStatus VM::executeLoadConst(const Instruction &instr) {
    if (instr.operand >= _constants->size()) {
        reportError(VMStatus::INVALID_INSTRUCTION,
                    "Constant index out of bounds");
        return VMStatus::INVALID_INSTRUCTION;
    }

    const Constant &constant = (*_constants)[instr.operand];
    Object obj;

    switch (constant.type) {
    case Constant::Type::INTEGER:
        obj = Object(constant.intValue);
        break;
    case Constant::Type::DECIMAL:
        obj = Object(constant.decimalValue);
        break;
    case Constant::Type::STRING:
        // 需要创建字符串对象
        obj = Object::create<nx::String>();
        // 这里需要设置字符串值
        break;
    case Constant::Type::BOOLEAN:
        obj = Object(constant.boolValue);
        break;
    case Constant::Type::NIL:
    default:
        // obj已经是nil
        break;
    }

    push(obj);
    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeLoadVar(const Instruction &instr) {
    if (instr.operand >= _variables->size()) {
        reportError(VMStatus::INVALID_INSTRUCTION,
                    "Variable index out of bounds");
        return VMStatus::INVALID_INSTRUCTION;
    }

    const std::string &varName = (*_variables)[instr.operand];
    Object value = _state.getVar(varName);
    push(value);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeStoreVar(const Instruction &instr) {
    if (instr.operand >= _variables->size()) {
        reportError(VMStatus::INVALID_INSTRUCTION,
                    "Variable index out of bounds");
        return VMStatus::INVALID_INSTRUCTION;
    }

    if (isStackEmpty()) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot store variable: stack is empty");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object value = pop();
    const std::string &varName = (*_variables)[instr.operand];
    _state.addVar(varName, std::move(value));

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executePop(const Instruction &instr) {
    if (isStackEmpty()) {
        reportError(VMStatus::STACK_UNDERFLOW, "Cannot pop: stack is empty");
        return VMStatus::STACK_UNDERFLOW;
    }

    pop().release();
    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeDup(const Instruction &instr) {
    if (isStackEmpty()) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot duplicate: stack is empty");
        return VMStatus::STACK_UNDERFLOW;
    }

    push(peek());
    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeAdd(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot add: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = add(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeSub(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot subtract: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = subtract(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeMul(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot multiply: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = multiply(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeDiv(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot divide: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();

    // 检查除零
    if (isNumeric(right)) {
        if (right.isValueT()) {
            if ((right.value.integer == 0) || (right.value.decimal == 0.0)) {
                reportError(VMStatus::DIVISION_BY_ZERO, "Division by zero");
                return VMStatus::DIVISION_BY_ZERO;
            }
        }
    }

    Object result = divide(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executePow(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot power: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = power(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeNeg(const Instruction &instr) {
    if (isStackEmpty()) {
        reportError(VMStatus::STACK_UNDERFLOW, "Cannot negate: stack is empty");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object value = pop();
    Object result = negate(value);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeEq(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot compare: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = equal(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeNeq(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot compare: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = notEqual(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeGt(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot compare: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = greaterThan(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeGte(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot compare: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = greaterEqual(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeLt(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot compare: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = lessThan(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeLte(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot compare: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = lessEqual(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeAnd(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot AND: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = logicalAnd(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeOr(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot OR: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object right = pop();
    Object left = pop();
    Object result = logicalOr(left, right);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeNot(const Instruction &instr) {
    if (isStackEmpty()) {
        reportError(VMStatus::STACK_UNDERFLOW, "Cannot NOT: stack is empty");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object value = pop();
    Object result = logicalNot(value);
    push(result);

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeCreateList(const Instruction &instr) {
    // 创建列表，操作数是列表长度
    size_t listSize = instr.operand;

    if (getStackSize() < listSize) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot create list: not enough elements");
        return VMStatus::STACK_UNDERFLOW;
    }

    // 这里需要创建列表对象并添加元素
    // 暂时创建一个空列表
    Object listObj = Object::create<nx::List>();

    // 从栈中弹出元素并添加到列表中
    for (size_t i = 0; i < listSize; ++i) {
        Object element = pop();
        // 这里需要将元素添加到列表中
        // listObj.get<nx::List>().addElement(element);
    }

    push(listObj);
    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeIndex(const Instruction &instr) {
    if (getStackSize() < 2) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot index: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object index = pop();
    Object container = pop();

    // 这里需要实现索引访问逻辑
    // 暂时返回nil
    push(Object());

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeSetIndex(const Instruction &instr) {
    if (getStackSize() < 3) {
        reportError(VMStatus::STACK_UNDERFLOW,
                    "Cannot set index: not enough operands");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object value = pop();
    Object index = pop();
    Object container = pop();

    // 这里需要实现索引赋值逻辑
    // 暂时不做任何操作

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeCall(const Instruction &instr) {
    if (instr.operand >= _variables->size()) {
        reportError(VMStatus::INVALID_INSTRUCTION,
                    "Function index out of bounds");
        return VMStatus::INVALID_INSTRUCTION;
    }

    const std::string &funcName = (*_variables)[instr.operand];

    // 这里需要实现函数调用逻辑
    // 暂时返回nil
    push(Object());

    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeReturn(const Instruction &instr) {
    // 函数返回，暂时不做处理
    _instructionPointer++;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeJump(const Instruction &instr) {
    _instructionPointer = instr.operand;
    return VMStatus::SUCCESS;
}

VMStatus VM::executeJumpIfFalse(const Instruction &instr) {
    if (isStackEmpty()) {
        reportError(VMStatus::STACK_UNDERFLOW, "Cannot jump: stack is empty");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object condition = pop();
    Object boolCondition = toBoolean(condition);

    if (!boolCondition.value.integer) {
        _instructionPointer = instr.operand;
    } else {
        _instructionPointer++;
    }

    return VMStatus::SUCCESS;
}

VMStatus VM::executeJumpIfTrue(const Instruction &instr) {
    if (isStackEmpty()) {
        reportError(VMStatus::STACK_UNDERFLOW, "Cannot jump: stack is empty");
        return VMStatus::STACK_UNDERFLOW;
    }

    Object condition = pop();
    Object boolCondition = toBoolean(condition);

    if (boolCondition.value.integer) {
        _instructionPointer = instr.operand;
    } else {
        _instructionPointer++;
    }

    return VMStatus::SUCCESS;
}

VMStatus VM::executeHalt(const Instruction &instr) { return VMStatus::SUCCESS; }

void VM::push(const Object &obj) {
    if (getStackSize() >= MAX_STACK_SIZE) {
        reportError(VMStatus::STACK_OVERFLOW, "Stack overflow");
        return;
    }
    _stack.push(obj);
}

Object VM::pop() {
    if (isStackEmpty()) {
        reportError(VMStatus::STACK_UNDERFLOW, "Stack underflow");
        return Object();
    }
    Object obj = _stack.top();
    _stack.pop();
    return obj;
}

Object VM::peek(size_t offset) const {
    if (offset >= _stack.size()) {
        // 不能在const函数中调用非const的reportError
        return Object();
    }

    std::stack<Object> temp = _stack;
    for (size_t i = 0; i < offset; ++i) {
        temp.pop();
    }
    return temp.top();
}

bool VM::isNumeric(const Object &obj) const {
    return obj.isType<Integer>() || obj.isType<Decimal>();
}

bool VM::isBoolean(const Object &obj) const { return obj.isType<Boolean>(); }

Object VM::toBoolean(const Object &obj) const {
    if (obj.isType<Boolean>()) {
        return obj;
    }

    // 其他类型转换为布尔值的逻辑
    if (obj.isValueT()) {
        if (obj.isType<Integer>()) {
            return Object(obj.value.integer != 0);
        } else if (obj.isType<Decimal>()) {
            return Object(obj.value.decimal != 0.0);
        }
    }

    return Object(false);
}

Object VM::add(const Object &left, const Object &right) {
    // 简化的加法实现
    if (left.isType<Integer>() && right.isType<Integer>()) {
        return Object(left.value.integer + right.value.integer);
    } else if (left.isValueT() && right.isValueT()) {
        double leftVal =
            left.isType<Integer>() ? left.value.integer : left.value.decimal;
        double rightVal =
            right.isType<Integer>() ? right.value.integer : right.value.decimal;
        return Object(leftVal + rightVal);
    }

    return Object(); // 返回nil表示错误
}

Object VM::subtract(const Object &left, const Object &right) {
    if (left.isType<Integer>() && right.isType<Integer>()) {
        return Object(left.value.integer - right.value.integer);
    } else if (left.isValueT() && right.isValueT()) {
        double leftVal =
            left.isType<Integer>() ? left.value.integer : left.value.decimal;
        double rightVal =
            right.isType<Integer>() ? right.value.integer : right.value.decimal;
        return Object(leftVal - rightVal);
    }

    return Object();
}

Object VM::multiply(const Object &left, const Object &right) {
    if (left.isType<Integer>() && right.isType<Integer>()) {
        return Object(left.value.integer * right.value.integer);
    } else if (left.isValueT() && right.isValueT()) {
        double leftVal =
            left.isType<Integer>() ? left.value.integer : left.value.decimal;
        double rightVal =
            right.isType<Integer>() ? right.value.integer : right.value.decimal;
        return Object(leftVal * rightVal);
    }

    return Object();
}

Object VM::divide(const Object &left, const Object &right) {
    if (left.isType<Integer>() && right.isType<Integer>()) {
        return Object(left.value.integer / right.value.integer);
    } else if (left.isValueT() && right.isValueT()) {
        double leftVal =
            left.isType<Integer>() ? left.value.integer : left.value.decimal;
        double rightVal =
            right.isType<Integer>() ? right.value.integer : right.value.decimal;
        return Object(leftVal / rightVal);
    }

    return Object();
}

Object VM::power(const Object &left, const Object &right) {
    if (left.isValueT() && right.isValueT()) {
        double leftVal =
            left.isType<Integer>() ? left.value.integer : left.value.decimal;
        double rightVal =
            right.isType<Integer>() ? right.value.integer : right.value.decimal;
        return Object(std::pow(leftVal, rightVal));
    }

    return Object();
}

Object VM::negate(const Object &obj) {
    if (obj.isType<Integer>()) {
        return Object(-obj.value.integer);
    } else if (obj.isType<Decimal>()) {
        return Object(-obj.value.decimal);
    }

    return Object();
}

Object VM::equal(const Object &left, const Object &right) {
    if (left.isValueT() && right.isValueT()) {
        if (left.isType<Integer>() && right.isType<Integer>()) {
            return Object(left.value.integer == right.value.integer);
        }
    }
}
} // namespace nx::vm