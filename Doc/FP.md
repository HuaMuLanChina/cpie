# Functional

#### 无状态&constness

```
int a = 1;
a = 2;
```

```
const int a = 1;
const int b = a + 1;
```

#### pure function

1.  
```
VALUE auto pureFn(const T&,...)
```
2.  无隐含输入输出

```
 int incTime()
 {
    return timer() + 1;
 }

 int incTime(const int time)
 {
    return time + 1;
 }
```

#### recursive 归纳法

for range breaks 无状态
for == recursive

#### view/expression

view: get/set(lvalue like)
expression: get

#### lazyness

   eval when get

#### curry

![Image](curry.png)

#### range/slice

shape based