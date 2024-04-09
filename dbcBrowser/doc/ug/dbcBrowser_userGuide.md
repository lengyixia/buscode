# DBC Browser用户使用手册

# 概述

DBC Browser可以用图形界面的方式来查看DBC文件，拥有直观，快捷，方便使用的特点。

由于使用DBC Browser必须对DBC文件有一个最基本的了解，所以先大致介绍以下该文件。

## DBC文件简要说明

DBC文件是Vector自主定义的数据库格式文件，主要用来描述单个CAN网络内的信息交互.
CAN总线上有4种报文：数据帧、远程帧、错误帧、超载帧。
其中只有数据帧真正承载数据。CAN数据库储存这些的数据帧的所有属性，这样当我们发现
了某条报文在总线上出现时，利用数据库中的数据，就能查询出相关的数据。比如这条报文
的收发者，以及其表示的意义。

在Vector格式的数据库中，数据被组织成了6种不同的对象(Object)：

- 信号（Signal）
- 报文（Message）
- 网络节点（Network Node），或者简称节点
- 环境变量（Environment Variable）
- 设备（ECU）
- CAN网络（Network）

对象是有级别的，高级的对象由若干低级对象附加额外的属性构成。如下图：

```
.
└── 网络(network)
    └── 设备(ECU)
        ├── 环境变量(Environment Variable)
        └── 节点(Node)
            └── 报文(Message)
                └── 报文信号(Mapped Signal)
                    └── 信号(Signal)
```

### 信号

信号（Singal）代表了信息的最小单位，也就是一个“值”。例如发动机转速，开关的位置等。其主要的属性有：name, length, Byte order, Value type。注意Byte order属性，我们
称之为“格式”，它可以设置为Motorola或者Intel，稍后会详细介绍。

### 报文信号

报文信号（Mapped signal）其实就是信号，区别在于当一个信号成为报文的组成部分时，它就会变成报文信号。因为它算是存在于报文中的，因此多了两个属性：

- Startbit: 起始位，也就是信号在报文中的位置。
- Receivers: 这个Signal会被哪个节点接收，这也是上图信号到节点的箭头的意义。

一个信号可以包含在多个报文中，之后会变成多个不同的报文信号，在有些程序中也叫映射的信号（Mapped Signal）。这是为了Singal可以重用，数据库中其它对象都不能这样重用。

### 报文

报文（Message）代表一条CAN报文，它就是在CAN总线上实际发送的内容。报文包含若干信号，有n ame, ID, DLC, Transmitters等属性，具体参考Help文档。需要说明的是，理论上只有一个节点会是报文的发送者，不过有些程序中可以设置多个。

另外，Message的属性页中的Layout，可以直观的设置Message包含的Message Signal的位置（也就是其Startbit属性），它编辑的并不是Message的属性。

### 网络节点

网络节点（Node），它几乎代表了一个设备（ECU）。之所以说几乎，首先是因为ECU还包含了环境变量 ，其次是因为有一种特殊的ECU模型，它叫做网关（Gateway）。
网关包含两个或更多节点，我们等会儿 再来说明它。

所以通常，节点 + 环境变量 = ECU，节点的主要属性就只有name而已。

### 环境变量

环境变量（Environment varisble），用来储存ECU中的数据，比如开关位置、传感器信号等。节点读写这些变量，同时，环境变量还能够被其它东西读写，比如虚拟的传感器。
环境变量的存在是为了更好的模拟ECU这个模型。节点利用环境变量和环境交换信息。

### ECU

上面已经差不多说明了，ECU其实就是节点和环境变量的组合，代表真实世界的仪器设备。在DBC Browser中，ECU的可设置的属性只有其包含哪些环境变量。ECU对象名字无法编辑的，它等于节点的名字。

### 网络

Network表示真实世界中的一条CAN总线，它包含若干ECU。

### 网关

网关（Gateway），是一种特殊的ECU，它包含多个节点，以及环境变量。各个节点属于不同的网络，通 过共用的环境变量交换数据。这样，各个网络就可以通过网关交换信息。这也是“网关”名字的由来。

# 程序使用指南

本程序为绿色免安装，直接执行dbc_browser.exe即可打开程序的主界面，如下图所示：

![主程序界面](images/app_main.png)

点击工具栏上的打开文件按钮，选择需要查看的dbc文件，可看到DBC文件解析后的结构显示。

![主程序界面](images/app_openFile.png)

![主程序界面](images/app_loaded.png)

程序界面分成了左右2部分，左半部分以树状的结构组织了DBC文件中的对象，右半部分则是对这些对象具体的描述。

## Networks

展开Networks节点，可以看到下面只有一个Network对象，即sample.dbc；在窗口的右侧则列出了该对象的属性，包括名称，协议，注释。

![Networks](images/app_networks.png)

## ECUs

展开ECUs节点，下面列出了DBC文件中定义的所有ECU对象。展开某个ECU，可以进一步查看该ECU的属性。

![ECU](images/app_ecu.png)

## Network nodes

展开Network nodes节点，下面列出了DBC文件中定义的所有Node对象。

![Nodes](images/app_nodes.png)

展开某个Node，可以看到该Node下面包含的所有Message和Signal对象，Message以Tx Messages和Rx Messages分类组织；同样，Signal也分成了Tx和Rx两个部分，便于用户查看和分析。
同时，在右侧的属性列表中显示了该Node包含的所有属性。

![Node对象](images/app_node.png)

同时，在最下方的状态栏，用户还可以查看该Node包含了多少个Signal对象。

右侧的属性列表会随着左侧的树节点而变化，例如，当用户点击Tx Messages的时候，右侧同样会显示其中包含的所有Message对象，跟左侧的不同就在于更加的详细，除了列出对象名外还显示了对象的主要属性。

![Node中的Message对象](images/app_node_msg.png)

同理，如果点击其他的节点也会显示相应的内容。

## Messages

可以说Message和Signal对象是整个DBC中最重要的部分。
点击Messages节点，可以看到DBC包含的所有Message对象，左侧显示列表，右侧显示属性。

![Messages](images/app_messages.png)

Message对象会以名称+ID的形式显示，需要注意的是这里的ID都是用16进制显示的，而DBC文件中的一般都是10进制格式。
点击任意一个Message对象，可以查看这个Message包含的所有Signal。

![Message对象](images/app_message.png)

由于右侧的属性显示不够清晰，当我们需要仔细的查看一个Message对象的属性的时候，可以双击该对象，调出属性窗口，如下图：

![Message属性窗口](images/app_message_attr.png)

该窗口根据不同的属性类别组织了Message相关的内容，用不同的分页进行显示。其中，

- Definition: 描述了Message的一些主要属性，比如长度等；
- Signals: 列表中显示的内容相同，显示了Message包含的所有Signal；
- Transmitters:	列举了所有可能会发送该Message的Node；
- Receivers: 列举了所有可能会接收该Message的Node；
- Attributes: 列举了该Message所包含的其他（包括用户自定义）的一些属性；
- Comment: 关于该Message的说明

## Signals

点击Signals节点，可以看到DBC包含的所有Signal对象，左侧显示列表，右侧显示属性。状态栏显示个数。

![Signals](images/app_signals.png)

Signal对象按照名称排序，如果该Signal包含枚举定义，则可以展开做进一步的查看。

![Signals Vt](images/app_signal_vt.png)

跟Message对象一样，双击某个Signal对象，可以调出属性窗口，查看该Signal对应的具体属性，如下图：

![Signal属性窗口](images/app_signal_attr.png)

其中各分页的定义如下：

- Definition: 描述了Signal的一些主要属性，比如长度，类型，取值范围等；
- Messages: 所属Message；
- Rceivers: 列举了所有可能会接收该Signal的Node；
- Attributes: 列举了该Signal所包含的其他（包括用户自定义）的一些属性；
- Value Description: 该Signal取值对应的枚举变量；
- Comment: 关于该Signal的说明



