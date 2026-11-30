
----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18910.9 | 0.0582639 | 1823.41ms | 213963 | 4890 | 193268 | 10790.1 | 0.06578 | 0.268077 | 1.21412 | 0.206494 | 0.000199875 | 3.45319e-06 | 1.383e-06 | 1(Win) | true |
| Glaze | 5564.19 | 0.083863 | 4440.39ms | 213963 | 2560 | 2.42133e+06 | 36672.2 | 0.175934 | 0.903277 | 3.61276 | 0.591747 | 0.000661574 | 9.68516e-06 | 5.65409e-06 | 2(Loss) | true |
