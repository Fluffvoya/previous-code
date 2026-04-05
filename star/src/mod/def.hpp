#ifndef STAR_MOD_DEF_HPP
#define STAR_MOD_DEF_HPP

#define STAR_MODULE(moduleName)                                                \
    class moduleName {                                                         \
      public:                                                                  \
        static bool isInitial;                                                 \
        static void require() {}                                               \
        static void initial() {

#define STAR_MODULE_REQUIRE(moduleName, ...)                                   \
    class moduleName {                                                         \
      public:                                                                  \
        static bool isInitial;                                                 \
        static void require() { ::star::require<__VA_ARGS__>(); }              \
        static void initial() {

#define STAR_MODULE_END                                                        \
    }                                                                          \
    }                                                                          \
    ;

#define STAR_MODULE_IMPLY(moduleName) bool moduleName::isInitial = false;

#endif // STAR_MOD_DEF_HPP