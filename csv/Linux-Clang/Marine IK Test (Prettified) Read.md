
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2583.61 | 0.18044 | 8282.04ms | 7351818 | 80 | 1.91819e+09 | 2.71374e+06 | 1.28718 | 0.958284 | 1(Win) | true |
| Jsonifier | 2569.87 | 0.0734256 | 8560.53ms | 7351818 | 80 | 3.21036e+08 | 2.72825e+06 | 0.265925 | 0.963412 | 2(Loss) | true |
| simdjson (ondemand) | 2101.39 | 0.182283 | 10043.3ms | 7351818 | 30 | 1.10967e+09 | 3.33648e+06 | 0.756561 | 1.1782 | 3(Loss) | true |
| Glaze | 2054.71 | 0.177296 | 5187.51ms | 7351818 | 40 | 1.46402e+09 | 3.41228e+06 | 0.261543 | 1.20496 | 4(Loss) | true |
