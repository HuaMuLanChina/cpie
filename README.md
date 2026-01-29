# cpie

#### 介绍
1.  c++ header only 
2.  numpy like functional/vectoric language reimplementation in c++
3.  maybe used in graphic/ai/data_science

#### 概念说明
核心数据结构tensor相当于numpy的数组
shape概念一致
一致的brodcasting机制
只有2个轴的定义为matrix
只有1个轴的定义为vec
但需要-1这样选择最后一个轴的时候需要用对应的大写指令（如对于对shape(6) 进行reshape(2,3)时可以x_reshape<2,3>()或x_Reshape<2,-1>）

#### 软件说明
fashion的numpy配fashion的模板元functional,view等
比较烧脑还在开发过程中...

1.  使用模板元推导和表达式模板对shape变形(reshape,tile....)作进行建模,使得所有的变形操作几乎没有cost.

2.  使用模板元推导对向量化计算作进行建模.

3.  函数式编程和模板的使用可以很方便的扩展新型数据.

4.  没有深层继承关系，源码易读.

#### 存在的问题
本软件还不能在严肃场景使用，可考虑部分使用(对shape进行变形如reshape这类操作)，原因如下:

1.  建模完成后的大量编译期数据直接抛给编译器生成代码使得指令量容易膨胀.(主要是数学运算部分和repr)

2.  建模完成后的大量编译器数据没有做并行优化，再加上指令膨胀，严重拖慢了执行效率.(主要是数学运算部分和repr)

#### 使用说明

1.  ubuntu:xmake gcc14/clang18(std::format gcc clang 需要较新才支持 而且只有repr调用 之后可能优化掉 支持更广泛) windows vs2022: xmake msvc
2.  没有文档具体使用参见example测试项目
3.  xmake 编译测试项目

#### 未来
个人项目资源人力有限，量力而行。

1.  转换编译器数据为运行期数据减少指令量
2.  对计算调用链进行追踪，在编译器获取调用堆栈，（并分析优化？）
3.  GPU支持？尝试
4.  ~~针对不同平台做指令优化？？？~~老腰累断

#### 相关

[打开新世界大门？用张量运算再解释矩阵乘法](https://www.bilibili.com/video/BV1WDmbYEErZ/?share_source=copy_web&vd_source=f1061ac70718ab42a7642947f637b0db)

[cpie numpy 调用对比测试](https://www.bilibili.com/video/BV12XiBYmELo/?share_source=copy_web&vd_source=f1061ac70718ab42a7642947f637b0db)

[cpie简介](https://www.bilibili.com/video/BV1VBCKYWEzt/?share_source=copy_web&vd_source=f1061ac70718ab42a7642947f637b0db)