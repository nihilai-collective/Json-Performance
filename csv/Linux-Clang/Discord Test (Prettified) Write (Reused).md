
----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15048.1 | 0.0576102 | 1343.88ms | 94370 | 4890 | 58051.4 | 5980.71 | 0.283613 | 0.334474 | 1.31838 | 0.226481 | 0.000216745 | 8.55745e-06 | 3.63188e-06 | 1(Win) | true |
| Glaze | 4746.14 | 0.0606938 | 2643.48ms | 94370 | 4890 | 647715 | 18962.4 | 0.435769 | 1.04799 | 4.12562 | 0.666091 | 0.00147311 | 1.58884e-05 | 7.68849e-06 | 2(Loss) | true |
