#ifndef STAR_DEF_FUNC_PTR_HPP
#define STAR_DEF_FUNC_PTR_HPP

template <class RT, class... Ts> using FuncPtr = RT (*)(Ts...);

#endif // STAR_DEF_FUNC_PTR_HPP
