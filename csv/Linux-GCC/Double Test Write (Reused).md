
----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 966.075 | 0.0951175 | 928.585ms | 1997 | 30 | 105.482 | 1971.37 | 0.0169059 | 5.34215 | 16.5453 | 0.749624 | 0.0010015 | 1.66917e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 932.628 | 0.151277 | 935.228ms | 1997 | 640 | 6107.53 | 2042.07 | 0.142727 | 5.53847 | 19.2484 | 1.24287 | 0.000614985 | 6.1029e-05 | 8.60666e-06 | 2(Loss) | true |
| Glaze | 703.424 | 0.0612751 | 988.042ms | 1798 | 4890 | 10909.9 | 2437.66 | 0.327533 | 7.34542 | 26.614 | 2.36263 | 0.00140363 | 0.000184936 | 8.67813e-05 | 3(Loss) | true |
