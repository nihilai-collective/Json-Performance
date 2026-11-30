
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3539.77 | 0.216191 | 990.609ms | 9378 | 1280 | 38190.5 | 2526.59 | 0.119033 | 1.42262 | 6.46417 | 1.26861 | 0.00159049 | 1.59949e-05 | 1.83275e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2946.76 | 0.124822 | 1043.95ms | 9378 | 2560 | 36741.4 | 3035.05 | 0.213086 | 1.73264 | 7.92514 | 1.27458 | 0.00201606 | 6.39379e-05 | 3.39475e-05 | 2(Loss) | true |
| Glaze | 2420.27 | 0.14052 | 1108.27ms | 9378 | 30 | 808.892 | 3695.27 | 0.00180414 | 2.07377 | 9.61111 | 1.88121 | 0.00303903 | 2.48809e-05 | 3.55442e-06 | 3(Loss) | true |
| simdjson (ondemand) | 2124.98 | 0.178558 | 1161.65ms | 9378 | 1280 | 72290.8 | 4208.78 | 0.122066 | 2.3592 | 10.1016 | 1.59448 | 0.00157999 | 9.38033e-05 | 4.88177e-05 | 4(Loss) | true |
