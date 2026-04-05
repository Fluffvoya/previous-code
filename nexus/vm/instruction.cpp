#include "instruction.hpp"

namespace nx::vm {

const char* getInstructionName(OpCode opcode) {
    switch (opcode) {
        case OpCode::LOAD_CONST:   return "LOAD_CONST";
        case OpCode::LOAD_INT:     return "LOAD_INT";
        case OpCode::LOAD_DECIMAL: return "LOAD_DECIMAL";
        case OpCode::LOAD_STRING:  return "LOAD_STRING";
        case OpCode::LOAD_TRUE:    return "LOAD_TRUE";
        case OpCode::LOAD_FALSE:   return "LOAD_FALSE";
        case OpCode::LOAD_NIL:     return "LOAD_NIL";
        case OpCode::LOAD_VAR:     return "LOAD_VAR";
        case OpCode::STORE_VAR:    return "STORE_VAR";
        case OpCode::POP:          return "POP";
        case OpCode::DUP:          return "DUP";
        case OpCode::ADD:          return "ADD";
        case OpCode::SUB:          return "SUB";
        case OpCode::MUL:          return "MUL";
        case OpCode::DIV:          return "DIV";
        case OpCode::POW:          return "POW";
        case OpCode::NEG:          return "NEG";
        case OpCode::EQ:           return "EQ";
        case OpCode::NEQ:          return "NEQ";
        case OpCode::GT:           return "GT";
        case OpCode::GTE:          return "GTE";
        case OpCode::LT:           return "LT";
        case OpCode::LTE:          return "LTE";
        case OpCode::AND:          return "AND";
        case OpCode::OR:           return "OR";
        case OpCode::NOT:          return "NOT";
        case OpCode::CREATE_LIST:  return "CREATE_LIST";
        case OpCode::INDEX:        return "INDEX";
        case OpCode::SET_INDEX:    return "SET_INDEX";
        case OpCode::CALL:         return "CALL";
        case OpCode::RETURN:       return "RETURN";
        case OpCode::JUMP:         return "JUMP";
        case OpCode::JUMP_IF_FALSE:return "JUMP_IF_FALSE";
        case OpCode::JUMP_IF_TRUE: return "JUMP_IF_TRUE";
        case OpCode::HALT:         return "HALT";
        default:                   return "UNKNOWN";
    }
}

} // namespace nx::vm