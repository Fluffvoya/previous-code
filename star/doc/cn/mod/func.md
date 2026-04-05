# mod模块函数

## require

```cpp
template <class... Ts> void require(); 
```

创建模块依赖关系。

| 类型参数 | 说明            |
|------|---------------|
| Ts   | 所依赖的模块，可以有多个。 |
### 使用示例
```cpp
...
star::require<star::MLog>();
star::Requirements::init();
star::Log::info("hello world");
...
```