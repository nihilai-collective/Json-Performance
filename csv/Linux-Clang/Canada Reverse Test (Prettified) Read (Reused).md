
----
### Canada Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2054.11 | 0.221844 | 8863.03ms | 5373214 | 30 | 9.18832e+08 | 2.49465e+06 | 0.236695 | 2.44924 | 12.3048 | 2.19413 | 0.00508206 | 0.0898534 | 0.00128062 | 1(Win) | true |
| simdjson (ondemand) | 1852.05 | 0.0637333 | 9773.9ms | 5373214 | 160 | 4.97528e+08 | 2.76683e+06 | 0.202058 | 2.72357 | 13.408 | 2.17789 | 0.00496794 | 0.109538 | 0.000126359 | 2(Loss) | true |
