# GC9005驱动库 #

## 简介

GC9005 BSP 板级驱动开发库

### 板载资源

| 硬件 | 描述 |
| ---  | --- |
| 内核 | Nuclei n600f |
| 架构 | 32-bit RV32IMAC |
| 主频 | 480 MHz |

## 首次clone编译注意事项

### A.因缺失软件包导致编译fail

​		packages下的部分软件包是从其他远程git服务器上clone下来的，无法push到本工程远程git服务器，所以首次从本工程的远程git服务器clone下来之后，需要使用RT-Thread Settings重新将对应的软件包添加进来，添加步骤如下：

1.打开RT-Thread Settings，将对应packages下没有源码的软件包从RT-Thread Settings中删除，点击保存；

2.重新点击 “添加软件包”，将对应的软件包添加进来，点击保存；

3.直至将所有缺失源码的软件包都add进来之后，即可重新编译。

### B.修改工程名称fail

​		使用RT-Thread Settings，会重置工程名称为默认值project（即gc9005-lib\GC9005LIB\.project文件中的name属性），没找到根本原因，为了规避此问题，修改了gc9005-lib\GC9005LIB\rt-thread\tools\building.py（详见TargetEclipse的输入参数），可以通过修改pro_name来规避，步骤如下：

1.将工程重命名

2.修改building.py中的pro_name

## 工具安装

### 安装RT-Thread Studio（略）

## 烧写及执行

### 编译程序（略）

### 下载程序（略）

正常下载的输出如下:

下载程序之后, 连接串口(115200-N-8-1), 可以看到 RT-Thread 的输出信息：

```
initialize rti_board_start:0 done

 \ | /
- RT -     Thread Operating System
 / | \     4.0.3 build Apr  9 2020
 2006 - 2020 Copyright by rt-thread team
do components initialization.
initialize rti_board_end:0 done
initialize dfs_init:0 done
initialize libc_system_init:0 done
initialize finsh_system_init:0 done
msh />
```

在串口终端(我这里使用的是TeraTerm)输入``ps``即可查看当前线程工作情况:

~~~
msh />ps
thread   pri  status      sp     stack size max used left tick  error
-------- ---  ------- ---------- ----------  ------  ---------- ---
thread01  19  suspend 0x00000158 0x0000018c    87%   0x00000005 000
thread00  19  suspend 0x00000158 0x0000018c    87%   0x00000005 000
tshell    20  running 0x00000258 0x00001000    18%   0x00000004 000
tidle0    31  ready   0x000000a8 0x0000018c    59%   0x0000000e 000
timer      4  suspend 0x000000f8 0x00000200    49%   0x00000009 000
main      10  suspend 0x00000168 0x00000800    36%   0x00000006 000
msh />
~~~

### 调试程序（略）


## 驱动支持情况

| 驱动 | 支持情况  |  备注  |
| ------ | ----  | :------:  |
| UART/CAN/CANFD/I2C/SPI/SDIO | 支持 |  |

**注:**

- 如果有开发者想适配更多的驱动, 请在对应目录下增加驱动适配支持。

## 联系人信息

维护人：
- [huyt](http://graphichina.9966.org:8088/yangtao.hu)

