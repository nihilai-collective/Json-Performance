
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 776.371 | 0.0846186 | 7968.33ms | 2090234 | 80 | 3.77635e+08 | 2.56759e+06 | 0.0269937 | 6.49031 | 29.6783 | 5.86254 | 0.0275871 | 0.10471 | 0.000886569 | 1(Win) | true |
| simdjson (ondemand) | 756.336 | 0.116464 | 8248.07ms | 2090234 | 30 | 2.82659e+08 | 2.6356e+06 | 0.253274 | 6.66534 | 31.7564 | 5.64949 | 0.0233827 | 0.104745 | 0.00108688 | 2(Loss) | true |
