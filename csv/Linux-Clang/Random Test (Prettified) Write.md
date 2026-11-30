
----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14280.4 | 0.0708398 | 6392.12ms | 837491 | 1280 | 2.00928e+06 | 55929.2 | 0.11887 | 0.353295 | 1.39568 | 0.240997 | 0.000457396 | 0.0144848 | 1.01755e-05 | 1(Win) | true |
| Glaze | 3865.87 | 0.100024 | 5495.13ms | 837491 | 1280 | 5.46616e+07 | 206601 | 0.172018 | 1.30099 | 4.56914 | 0.770729 | 0.00635528 | 0.0574603 | 3.56067e-05 | 2(Loss) | true |
