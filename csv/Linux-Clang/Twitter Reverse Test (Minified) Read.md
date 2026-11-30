
----
### Twitter Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 705.707 | 0.0623828 | 9296.5ms | 264040 | 640 | 3.17103e+07 | 356817 | 0.0630677 | 7.16839 | 26.958 | 5.0683 | 0.024028 | 0.00107389 | 7.20653e-05 | 1(Win) | true |
| simdjson (ondemand) | 279.839 | 0.093613 | 5720.91ms | 264040 | 320 | 2.27062e+08 | 899831 | 0.0812551 | 17.9575 | 72.6718 | 12.7161 | 0.0909781 | 0.000759177 | 0.000142852 | 2(Loss) | true |
