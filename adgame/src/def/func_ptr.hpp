#ifndef ADGAME_FUNC_PTR_HPP
#define ADGAME_FUNC_PTR_HPP
template<class RT, class... Ts> using FuncPtr = RT (*)(Ts...);
#endif