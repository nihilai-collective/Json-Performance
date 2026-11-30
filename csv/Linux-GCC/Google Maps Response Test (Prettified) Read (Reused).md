
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3072.22 | 0.0428966 | 1576.01ms | 25388 | 320 | 3657.19 | 7880.9 | 0.15753 | 1.68625 | 8.2567 | 1.43706 | 0.00164694 | 1.03395e-05 | 2.21561e-06 | 1(Win) | true |
| simdjson (ondemand) | 2465.54 | 0.0279963 | 1770.68ms | 25388 | 4890 | 36961.1 | 9820.12 | 0.179523 | 2.0733 | 9.14412 | 1.59469 | 0.00211211 | 1.53527e-05 | 5.35654e-06 | 2(Loss) | true |
