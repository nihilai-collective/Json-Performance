
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 448.809 | 0.113049 | 5903.76ms | 1834197 | 30 | 5.82403e+08 | 3.89748e+06 | 0.153089 | 11.2568 | 57.5586 | 12.2079 | 0.0386896 | 0.333812 | 0.000398576 | 1(Win) | true |
| simdjson (ondemand) | 269.158 | 0.0978611 | 9801.93ms | 1834197 | 30 | 1.21344e+09 | 6.49888e+06 | 0.129069 | 18.7888 | 104.943 | 21.1374 | 0.0434248 | 0.790594 | 0.00813246 | 2(Loss) | true |
