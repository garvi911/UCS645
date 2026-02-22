LAB REPORT – Assignment 2

Performance Evaluation of OpenMP Programs using Parallel Metrics

Experiment 1: Execution Time Measurement

In this experiment, OpenMP parallel loops were implemented and execution time was measured using omp_get_wtime(). The program was executed with 1 thread (T₁) and multiple threads (Tₚ) to compare performance. This forms the foundation for calculating speedup and efficiency.

Experiment 2: Speedup and Efficiency

Speedup measures how much faster the parallel program runs compared to serial execution. Efficiency how effectively threads are utilized. Good efficiency (>70%) indicates minimal overhead and balanced workload distribution.

Strong Scaling vs Weak Scaling

Strong scaling keeps the problem size fixed while increasing threads, demonstrating Amdahl’s Law and its diminishing returns due to serial portions. Weak scaling increases problem size proportionally with threads, aligning with Gustafson’s Law and emphasizing throughput growth. Strong scaling often exposes bottlenecks like synchronization and memory limits.

Cost Metric

The cost metric evaluates whether parallelization is cost-optimal. Ideally, cost should equal serial time (T₁). If cost increases significantly, it indicates overhead due to thread management or synchronization.

Scheduling and Load Imbalance

Different OpenMP scheduling policies (static, dynamic, guided) were tested to analyze load imbalance. Static scheduling has low overhead but performs poorly for irregular workloads. Dynamic and guided scheduling improve workload distribution but introduce slight runtime overhead.

Load Imbalance Metric

Imbalance quantifies unfair workload distribution. A high imbalance means some threads remain idle while others are still computing, reducing overall scalability and acting like an artificial serial fraction.

Synchronization Overhead (Critical vs Atomic vs Reduction)

Critical sections serialize access and significantly reduce scalability. Atomic operations reduce overhead using hardware-level instructions. Reduction is most efficient because threads compute locally and merge results at the end, enabling near-linear scaling.

Barrier Cost

OpenMP loops include implicit barriers where threads wait for the slowest thread. Excess barriers increase idle time and reduce scalability. Barrier wait time directly impacts performance when load imbalance exists.

False Sharing

False sharing occurs when threads modify variables located on the same cache line, causing excessive cache invalidations. Padding was used to isolate variables and eliminate cache contention. The padded version significantly improved performance and reduced cache miss rate and CPI.

Memory Bandwidth Saturation

The Triad kernel (A = B + αC) demonstrated memory-bound behavior. As threads increase, memory bandwidth becomes the bottleneck, limiting speedup. Effective bandwidth was calculated using total data moved divided by execution time.

Energy & Practical Metrics

Energy-to-solution shows the tradeoff between power consumption and execution time. Increasing threads reduces execution time but increases power usage. Optimal parallel design balances speed, efficiency, and energy consumption.

Conclusion

This assignment demonstrated how performance metrics such as speedup, efficiency, cost, imbalance, and bandwidth reveal real-world limitations of parallel systems. Factors like synchronization overhead, memory bottlenecks, false sharing, and scheduling policies significantly influence scalability. Proper optimization techniques are essential for achieving efficient and cost-effective parallel execution.