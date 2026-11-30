
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2539 | 0.325432 | 8595.92ms | 7351818 | 80 | 6.46065e+09 | 2.76142e+06 | 0.488725 | 0.975037 | 1(Win) | true |
| Jsonifier (two-stage) | 2452.11 | 0.190152 | 9086.37ms | 7351818 | 40 | 1.18242e+09 | 2.85927e+06 | 0.101915 | 1.00954 | 2(Loss) | true |
| simdjson (reflection) | 2248.46 | 0.182715 | 9801.4ms | 7351818 | 160 | 5.19382e+09 | 3.11823e+06 | 0.0551363 | 1.10104 | 3(Loss) | true |
| Glaze | 1920.95 | 0.110265 | 5724.79ms | 7351818 | 30 | 4.85911e+08 | 3.64988e+06 | 0.652406 | 1.28873 | 4(Loss) | true |
| simdjson (ondemand) | 1789.44 | 2.20191 | 5901.51ms | 7351818 | 30 | 2.23293e+11 | 3.91813e+06 | 0.938513 | 1.38345 | 5(Loss) | true |
