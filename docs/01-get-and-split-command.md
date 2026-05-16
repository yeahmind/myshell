# 阶段目标

本次阶段主要实现获取命令和将命令切分成多个 tokens。例如：我们接收到了 ` ls -l ` 这个命令，那么在拆分则是将其分成两个 tokens ` ls ` 和 ` -l `

# 实现方法

（一）接收命令当前使用的是 ` getline() ` 函数。当配合 while 循环就可以实现 command-line 的效果，源源不断的接收数据。

``` c

while (1) {
        printf("asd>");
        if (get_command()){
            ...
        }
    }

```

（二）切分 tokens 则是使用 ` strtok() `，考虑到切割后存在多个 tokens 由此就有了 ` tokens[] ` 数组。又因为有了下标方便确定 tokens 的范围就有了 ` nums ` 又因为 ` tokens[] ` 与 ` nums ` 联系紧密因此使用使用结构体联系在一起。

``` c

// tokens.h

#define MAX_TOKENS 128

typedef struct 
{
    char *tokens[MAX_TOKENS];  // store all tokens
    int nums;                  // indicate that how much tokens
}Command;



//tokens.c

int split_command(Command* cmd){
    char *tok;
    int i = 0;  // temperory counter for cmd->nums

    tok = strtok(buffer, " ");
    while (tok != NULL)
    {
        cmd->tokens[i++] = tok;
        tok = strtok(NULL, " ");
    }
    
    cmd->nums = i;
    return i;
}

```

# 反思

本阶段的代码量极其少，但实际却花了很长时间。我认为有以下几点原因，分别为两个方面：

## （一）个人习惯方面

少量的代码，简单的逻辑。编写时却频繁卡壳，感觉不知道现在处于哪一步，接下来该做什么。我认为很大的原因是出在编写前没有分析确定好大致的框架，以及没有做循环不变量来确定正确性。  
总结：1. 没有构思好框架 2. 没有做循环不变量来验证正确性

## （二）技术方面

同样影响项目进度的还有技术方面的问题。比如在编写 Makefile 、阅读 man pages 以及编写 C 代码时。

### 1）Makefile

在编写 Makefile 时，我经历的数次编译出错。通过

#### 模式规则与普通变量展开的混淆

在编写 Makefile 时，因为 rule 的依赖文件、目标文件与 gcc 搭配使用频繁出错，从而导致了后续编写时经常感到目标模糊。通过深入的学习得到了有效的改变。

1. 模式规则工作的流程如下：
   - 遍历目标目录，找到所有匹配的字符
   - 集合所有匹配到的字符
   - 将匹配到的字符如 for 一样替换掉依赖和目标处


#### GCC 的“多对一”合并惨案

1. 报错：   
` gcc -c src/main.c src/tokens.c -o /home/ye/biu/myshell/build/main.o `  
` gcc: fatal error: cannot specify ‘-o’ with ‘-c’, ‘-S’ or ‘-E’ with multiple files `

2. 错误的语法： ` $(CC) -c $(SRCS) -o $(@) `
    > 假设：  
    > \$(SRCS) 展开后 ` src/main.c src/tokens.c `  
    > \$(@) 展开后 ` main.o `
3. 底层解析：-E 仅预处理 | -S 预处理加编译 | -c 预处理加编译加汇编 这三个参数都是

#### 编译/生成的文件在 Makefile 同级目录下

``` Makefile

%.o: src/%.c
    $(CC) -c $(SRCS)

```

在编译和生成文件时我想指定其存储的位置，一开始使用的是如上的代码。后来通过改变两个地方解决


``` Makefile

$(BUILD_DIR)/%.o: src/%.c
    $(CC) -c $(SRCS) -o 

```

#### .DEFAULT_GOAL 引发的惨案

.DEFAULT_GOAL 用于确定 Makefile 的最终目标，也可以理解为项目最终的蓝图

该 Makefile 的终极目标 asd 与 最终目标 build/asd 冲突，因此会出现
``` make: *** No rule to make target 'asd'.  Stop. ``` 报错

```Makefile

.DEFAULT_GOAL = asd

$(OBJS) = a.o b.o

build/asd : a.o b.o
    @echo "  + GCC $<"
    @$(CC) -o $(@) $(OBJS)

```

通过将 asd 对 build/asd 进行映射： ``` asd : build/asd ``` 可解决该问题

```Makefile

.DEFAULT_GOAL = asd

$(OBJS) = a.o b.o

asd : build/asd
build/asd : a.o b.o
    @echo "  + GCC $<"
    @$(CC) -o $(@) $(OBJS)

```
