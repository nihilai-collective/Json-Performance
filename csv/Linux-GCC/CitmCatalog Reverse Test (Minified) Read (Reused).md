
----
### CitmCatalog Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 773.38 | 0.0446496 | 8368.34ms | 500299 | 640 | 4.85611e+07 | 616931 | 0.0398119 | 6.56211 | 33.4377 | 6.92673 | 0.0166032 | 0.010636 | 0.000175073 | 1(Win) | true |
| simdjson (ondemand) | 430.388 | 0.0450196 | 7250.45ms | 500299 | 320 | 7.97064e+07 | 1.10859e+06 | 0.0851018 | 11.7354 | 62.371 | 12.8396 | 0.0304327 | 0.010753 | 0.000169392 | 2(Loss) | true |
