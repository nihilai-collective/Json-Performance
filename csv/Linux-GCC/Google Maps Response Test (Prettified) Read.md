
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2756.95 | 0.0977388 | 1602.08ms | 25388 | 320 | 23576.8 | 8782.13 | 0.0748884 | 1.85171 | 9.12419 | 1.55731 | 0.00188906 | 8.24701e-06 | 3.32342e-06 | 1(Win) | true |
| simdjson (ondemand) | 2309.48 | 0.0962595 | 1789.26ms | 25388 | 30 | 3055.18 | 10483.7 | 0.0708535 | 2.23937 | 9.61862 | 1.70636 | 0.00265086 | 6.56478e-06 | 1.31296e-06 | 2(Loss) | true |
