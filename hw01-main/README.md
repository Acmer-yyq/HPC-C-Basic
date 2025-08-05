# 高性能并行编程与优化 - 第01讲的回家作业

通过 pull request 提交作业。会批分数，但是：

没有结业证书，回家作业仅仅作为评估学习效果和巩固知识的手段，不必为分数感到紧张 :)
量力而行，只要能在本课中，学到昨天的自己不懂的知识，就是胜利，没必要和别人攀比。

- 课件：https://github.com/parallel101/course
- 录播：https://space.bilibili.com/263032155

作业提交时间不限 :) 即使完结了还想交的话我也会看的~ 不过最好在下一讲开播前完成。

- 如何开 pull request：https://zhuanlan.zhihu.com/p/51199833
- 如何设置 https 代理：https://www.jianshu.com/p/b481d2a42274

## 作业要求

在 main.cpp 中为了导出两个"美好的图像"，使用了 `stb_image_write.h` 这个头文件。
他在 CMakeLists.txt 中也引用了 stbiw 这个库，然而这个库还没有被定义。

你的任务就是 **定义 stbiw 这个库**，他的内容应该包含 `stbi_write_png()` 的实现，
以及允许通过尖括号导入头文件 `<stb_image_write.h>`。

运用上课所学知识，尽量不修改 main.cpp 的内容，只修改 stbiw 子目录下的内容，
完成任务。最好以子模块 + 库的形式，实在不行的话直接改 main.cpp 也可以。

运行成功后，应该会在主程序同目录发现两个"美好的图像"：mandel.png 和 rainbow.png

## 参考信息

stb_image_write.h 原仓库地址: https://github.com/nothings/stb

你需要在一个且仅一个 .cpp 文件定义了 `STB_IMAGE_WRITE_IMPLEMENTATION` 这个宏，
才能决定让 stbi 系列函数在这里实现。

如果你不仅完成了作业，还能解释清楚为什么 stbi 必须要这样设计，可能会给你满分！

## 采分点提示

像这样：
```cmake
target_compile_definitions(stbiw PUBLIC -DSTB_IMAGE_WRITE_IMPLEMENTATION)
```
是不行的，因为 mandel.cpp 和 rainbow.cpp 两个文件都 include 了 stb_image_write.h，
这样同一个函数会被定义两遍！

思路：
1、main函数会用到mandel和rainbow，而这俩都要依赖stbiw文件下的stb_image_write.h文件里的函数
所以cmake要添加子目录：
add_subdirectory(stbiw)，
并且链接到stbiw：
add_subdirectory(stbiw)，

2、对于stbiw文件
add_library(stbiw STATIC mystbiw.cpp)
将 mystbiw.cpp 编译为静态库（libstbiw.a 或 stbiw.lib）。
如果 mystbiw.cpp 依赖 STB 图像写入库（如 stb_image_write.h），需确保该头文件存在。
target_include_directories(stbiw PUBLIC .)
PUBLIC 表示当前目录（.）会被添加到：
库自身的编译头文件路径。
依赖该库的其他目标（如可执行文件）的头文件路径。
允许其他项目通过 #include "stb_image_write.h" 直接引用头文件。
这样甚至可以用 <stb_image_write.h> 来引用这个头文件了，因为通过 target_include_directories 指定的路径会被视为与系统路径等价

3、对于宏#define STB_IMAGE_WRITE_IMPLEMENTATION
stbi 是一个头文件库，函数的实现也是在头文件中的，如果不用一个开关控制一下，那么每个 #include 的文件里面都会有相同的实现内容，编译之后生成的obj文件链接的时候会有多重定义的问题。所以只能在一个cpp文件中有函数的实现，其他文件只能是声明，这个#define就是干这个的。