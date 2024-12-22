## compile time
    没有循环，全展开，以及其它编译期计算(访问偏移)
## mp/core

    std::integer_sequence<T, Idx...> -> idx_sequence 
    mem_order -> not in use
    size_t -> t_dimension
    idx_sequence<t_dimension, _Tindices...> -> shape

## mp/core/virtual_primary_template

### type traits

####   access 
    get
####   bijective
    映射后的数据和源数据是否是1对1
####   constness
    true only get
####   contiguous
    拥有数据的是否物理连续
####   dimension
    dimension_t<dimension>::type -> shape
####   expression
    views only get
####   make
    default tensor make
####   repr
    测试打印输出
####   tensor_like
    是否被定义为tensor
####   trace
    追踪源
####   type_name
    数据类型的字符串表示用于repr
####   value_ptr
    数据指针(拥有数据的话)
####   view
    is_view是否是数据视图