# cpie

#### 介绍
1.  c++ header only 
2.  numpy like functional/vectoric language re-reimplementation in c++
3.  graphic

#### 概念说明
核心数据结构tensor相当于numpy的数组
shape概念一致
一致的brodcasting机制
只有2个轴的定义为matrix
只有1个轴的定义为vec
轴作为参数时暂时还没哟至此负数，比如最后一维时-1

#### 软件架构
fashion的numpy配fashion的模板元functional,view等
比较烧脑还在开发过程中...

1.  使用大量模板元编程在编译期间处理shape信息以正确处理数据。

2.  本项目是作为另一个工程的子项目分离出来，还在构建中，还有一些
设计目标未实现，会根据项目的需要实现功能，不会完全实现numpy中的所
有操作。但是会完成shape类型解析和一些最基础的操作，所以照葫芦画瓢
扩展应该不难.

3.  设计追求精简，还没有精力写文档，代码中关键部分有注释，使用参考test目录下使用测试。

4.  对数据类型进行定义解析，易于扩展是本作的设计目标之一。

5.  向量化计算的formulation，但精力有限应该不会做细致的并行优化，
设计上可以通过for_loop委托的lamda的index参数将计算分配到
并行计算单元来简单的进行一致性优化。

#### 使用说明

1.  gcc14 clang18(std::format support version) 
2.  没有文档具体使用参见pie_test测试项目
3.  所有数据都是栈分配，没有规划堆，大型数据考虑分块处理
4.  个人项目，本作测试的力度不强

#### 备注
本项目是在一个大项目分出来的，有些命名和namespace嵌套，应该不影响使用
#### 相关
[打开新世界大门？用张量运算再解释矩阵乘法]https://www.bilibili.com/video/BV1WDmbYEErZ/?spm_id_from=333.999.list.card_archive.click&vd_source=f32bae616079ae4b73605b53b1f05a2d