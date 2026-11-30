
----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1804.34 | 0.0280231 | 6467.58ms | 1922245 | 320 | 2.59397e+07 | 1.01599e+06 | 0.154315 | 2.79716 | 11.2027 | 1.5799 | 0.00546233 | 0.058327 | 6.44494e-05 | 1(Win) | true |
| simdjson (reflection) | 1342.69 | 0.146026 | 8674.51ms | 1922245 | 40 | 1.58997e+08 | 1.36532e+06 | 0.0324493 | 3.72974 | 13.5126 | 1.1344 | 0.00875426 | 0.0504002 | 5.47277e-05 | 2(Loss) | true |
| Glaze | 975.659 | 0.512538 | 5570.57ms | 1833577 | 30 | 2.53149e+09 | 1.79226e+06 | 0.488369 | 5.13732 | 16.048 | 1.05269 | 0.000994141 | 0.0498236 | 7.62808e-05 | 3(Loss) | true |
