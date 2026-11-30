
----
### Twitter Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 773.175 | 0.0962918 | 8255.97ms | 4219119 | 40 | 1.00445e+09 | 5.20408e+06 | 0.438158 | 6.55703 | 25.4897 | 4.7086 | 0.0223786 | 0.0544606 | 0.00176231 | 1(Win) | true |
| simdjson (ondemand) | 285.663 | 0.0989544 | 10025.9ms | 4219119 | 40 | 7.77082e+09 | 1.40854e+07 | 0.0569734 | 17.5743 | 72.1606 | 12.5796 | 0.083203 | 0.0565207 | 0.0112741 | 2(Loss) | true |
