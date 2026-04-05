# mod模块声明

## STAR_MODULE

`#define STAR_MODULE(moduleName)`

该宏声明一个不依赖其他模块的模块，可以直接在宏的后面跟随模块初始化代码，必须结合`STAR_MODULE_END`，`STAR_MODULE_IMPLY`来使用。

| 参数         | 说明   |
|------------|------|
| moduleName | 模块名。 |

## STAR_MODULE_REQUIRE

`#define STAR_MODULE_REQUIRE(moduleName, ...)`

该宏声明一个依赖其他模块的模块，和`STAR_MODULE`类似。

| 参数         | 说明            |
|------------|---------------|
| moduleName | 模块名。          |
| ...        | 所依赖的模块，可以有多个。 |

## STAR_MODULE_END

`#define STAR_MODULE_END`

模块结束标志，模块的初始化代码应在`STAR_MODULE`或`STAR_MODULE_REQUIRE`与`STAR_MODULE_END`之间。

## STAR_MODULE_IMPLY

`#define STAR_MODULE_IMPLY(moduleName)`

模块声明在编译文件中的必须出现部分。

| 参数         | 说明   |
|------------|------|
| moduleName | 模块名。 |

## 示例
```cpp
// example_mod.hpp
#include "modules/log.hpp"
#include "modules/mod.hpp"

STAR_MODULE_REQUIRE(MExample,MLog,MMod)
star::Log::info("MExample init.");
STAR_MODULE_END

//example_mod.cpp
#include "example_mod.hpp"

STAR_MODULE_IMPLY(MExample)
```
