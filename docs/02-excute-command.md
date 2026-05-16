### shell 执行命令的过程

shell 处理命令或是运行程序有两种处理逻辑
1. 对于绝对路径或是 ` ./ ` 来说：直接判断指定目录下的文件是否存在同时同时是否拥有执行的权限

```c
//  绝对路径
/bin/ls

//   ./ 
./file
```

2. 对于只有命令名：通过判断**环境参数 envp 下的 $PATH 变量里的地址是否存在着该命令名的文件**

```c
// 假设 envp 下的 PATH 如下内容
PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/usr/lib/wsl/lib

依次判断这些目录下是否存在着该命令名的文件

```

### 为什么在 $PATH 里找不到 ls

因为 PATH 里只包含了目录。Linux 下有众多命令同时也有自己安装的命令，那么同一目录下的众多的命令都存在这，那必然导致 PATH 字符串长度爆炸，显然这并不合理。所以说只包含目录，能有效的解决这种问题

### 对 envp 的内容进行直接修改

```c

// 假设 envp[pos] = /usr/local/sbin:/usr/local/bin
// 错误的原因：将系统环境变量传送给会修改字符串内容的函数

char* tok = strtok(envp[pos] + 5, ":");

```



## NULL-terminated array

```c
char *path[128] = {"a","b",NULL}
```

最近在编写项目时，学习到对指针数组添加 `NULL` 的好处
- 可以**设立边界**，高效解决遍历数组冲出边界问题