
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2563.32 | 0.0984126 | 8495.57ms | 7351818 | 160 | 1.15933e+09 | 2.73522e+06 | 0.190168 | 1.94401 | 8.47563 | 1.55091 | 0.00985778 | 0.0608103 | 0.0020133 | 1(Win) | true |
| Jsonifier | 2375.79 | 0.170751 | 9221.21ms | 7351818 | 30 | 7.61763e+08 | 2.95112e+06 | 0.10732 | 2.12187 | 8.81955 | 1.90041 | 0.00654535 | 0.0334329 | 0.000382005 | 2(Loss) | true |
| simdjson (ondemand) | 2130.17 | 0.111872 | 10289ms | 7351818 | 80 | 1.08467e+09 | 3.2914e+06 | 0.231371 | 2.34958 | 10.0914 | 1.59269 | 0.0100248 | 0.061218 | 0.00186621 | 3(Loss) | true |
| Glaze | 2115.73 | 0.0803364 | 10298.1ms | 7351818 | 160 | 1.134e+09 | 3.31387e+06 | 0.235582 | 2.34843 | 11.0267 | 2.24186 | 0.00913547 | 0.0332211 | 0.000332274 | 4(Loss) | true |
