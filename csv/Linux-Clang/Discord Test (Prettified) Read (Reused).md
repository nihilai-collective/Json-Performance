
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2492.5 | 0.017776 | 4281.76ms | 83958 | 4890 | 159451 | 32123.8 | 0.0628976 | 2.05441 | 9.40829 | 1.66346 | 0.00325562 | 6.0601e-06 | 2.27741e-06 | 1(Win) | true |
| simdjson (ondemand) | 2028.65 | 0.0455122 | 5026.76ms | 83958 | 1280 | 413025 | 39468.9 | 0.118191 | 2.50607 | 10.2985 | 1.59971 | 0.00937278 | 1.25714e-05 | 2.92185e-06 | 2(Loss) | true |
