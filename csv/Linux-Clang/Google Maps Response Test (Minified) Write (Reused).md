
----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12886.8 | 0.146265 | 817.769ms | 11812 | 4890 | 7993.77 | 874.138 | 0.222673 | 0.41178 | 2.05139 | 0.268456 | 8.65641e-05 | 2.86354e-05 | 1.19978e-05 | 1(Win) | true |
| Glaze | 4318.29 | 0.16497 | 998.42ms | 11812 | 2560 | 47410.1 | 2608.62 | 0.0430998 | 1.18961 | 5.37437 | 0.765324 | 0.000494002 | 3.43599e-05 | 1.43194e-05 | 2(Loss) | true |
