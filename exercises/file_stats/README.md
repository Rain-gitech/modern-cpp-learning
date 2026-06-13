# file_stats 综合练习

目标是从空骨架实现以下命令：

```text
file_stats <directory> [--recursive]
```

## 阶段 1：定义数据模型

定义扩展名统计、总统计、错误码、错误信息，以及
`std::variant<Statistics, Error>` 结果类型。不要使用异常作为普通分支控制。

验收：

- 能表示文件数与总字节数。
- 能按扩展名保存数量和字节数。
- 能区分不存在、非目录、权限和其他 I/O 错误。

## 阶段 2：非递归扫描

使用 `std::filesystem::directory_iterator` 扫描普通文件。无扩展名统一使用 `<none>`。

验收：

- 空目录返回零统计。
- 子目录中的文件不计入。
- 同扩展名文件正确累计。

## 阶段 3：递归扫描

根据布尔参数选择 `recursive_directory_iterator`，复用单文件累计逻辑。

验收：

- `--recursive` 包含任意层级的普通文件。
- 遍历或读取大小失败时返回明确错误。

## 阶段 4：稳定输出和 CLI

按扩展名字典序输出，并为参数错误和各类扫描错误返回 README 中定义的退出码。

验收：

- 输出顺序不依赖目录枚举顺序。
- 未知参数显示 usage。
- 错误写入标准错误流，成功统计写入标准输出流。

## 阶段 5：自动测试

用临时目录创建 `.txt`、`.cpp`、无扩展名文件和嵌套目录，验证递归与非递归结果。
运行：

```bash
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

完成后对照 `src/file_stats` 和 `tests/file_stats_tests.cpp`。重点比较接口、错误处理和测试边界，
不要只比较代码是否逐行相同。
