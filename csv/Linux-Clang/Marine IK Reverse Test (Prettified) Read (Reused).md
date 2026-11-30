
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2811.85 | 0.122 | 8451.04ms | 7351818 | 80 | 7.40319e+08 | 2.49347e+06 | 0.0787019 | 1.77786 | 7.86772 | 1.39901 | 0.00959113 | 0.0541208 | 0.000327062 | 1(Win) | true |
| Jsonifier | 2508.57 | 0.0733514 | 9339.99ms | 7351818 | 160 | 6.72472e+08 | 2.79492e+06 | 0.0293639 | 2.00129 | 8.1968 | 1.75955 | 0.00612709 | 0.0268038 | 0.00130452 | 2(Loss) | true |
| simdjson (ondemand) | 2326.83 | 0.0880251 | 10109.3ms | 7351818 | 160 | 1.12562e+09 | 3.01321e+06 | 0.0662545 | 2.16343 | 9.34243 | 1.4187 | 0.00878457 | 0.0535477 | 0.00199717 | 3(Loss) | true |
| Glaze | 2258.29 | 0.115519 | 5017.46ms | 7351818 | 80 | 1.02903e+09 | 3.10466e+06 | 0.0195213 | 2.21352 | 10.2822 | 2.0682 | 0.00874652 | 0.0272257 | 0.000490042 | 4(Loss) | true |
