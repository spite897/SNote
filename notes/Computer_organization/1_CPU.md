# Plog
- program: **Computer_Architecture** 
- status: **done** 
  
-----------------------------------------------------------------------------

> - 冯诺依曼架构 : Fetch -> Decode -> Execute ( loop till shutdown )
> - 哈佛架构  : 两组独立的存储器及总线 可同时访问指令与数据
> - IPC       : 每时钟周期内平均指令执行数
> - CPU 流水线 (pipeline) :
        > 读指令 解码器 执行 写回 同时进行 以提高 IPC 。
> - Structural Hazard   : 硬件调用冲突
> - Data Hazard         : 依赖前文指令的结果 但先于前者执行
> - Control Hazard      : 面对 JMP 指令 不知道该读哪一条
> - Data Forwarding     : 在 Write back 执行前 从 ALU 获得参数
> - Branch Prediction   : 推测 JMP 方向 如果失败就清空流水线
> - Out-of-Order Execution : 按照数据准备先后的顺序执行

**CPU 多核心 (multi-core)**
- 多个核心有各自的独立缓存 同时共用一个缓存 通过内存控制器访问同一块内存
- 调度器 (Scheduler)    : 分配不同的进程和线程 到不同的核心
- amdahl's law          : 多核心理论最高加速比 与指令中必须串行执行的比例呈反比

> - ILP : 指令级并行
> - 超线程 (Hyper-threading / SMT) : 一个线程缓存未命中时 核心可以切换到另一个
>   线程 实现一个物理核心视为两个逻辑核心

- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

缓存命中
- 请求的数据在缓存中找到

局部性原理
- 时间局部性 : 同一个数据可能会重复访问
- 空间局部性 : 访问的一组数据可能相邻

缓存替换策略
- LRU (Least Recently Used)
- LFU (Least Frequently Used)
- FIFO
- Random

缓存未命中的类型
- 强制未命中    : 第一次访问数据
- 容量未命中    : 工作集 (数据组) 大于缓存容量
- 冲突未命中    : 数据被映射到同一个缓存位置

-----------------------------------------------------------------------------
