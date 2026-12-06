
----
### Canada Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2184.72 | 0.273297 | 8502.75ms | 5373214 | 40 | 1.64364e+09 | 2.34552e+06 | 0.180873 | 2.3033 | 11.1996 | 2.09209 | 0.00505776 | 0.0898439 | 0.000972714 | 1(Win) | true |
| simdjson (ondemand) | 1948.17 | 0.12565 | 9357.95ms | 5373214 | 80 | 8.73841e+08 | 2.63031e+06 | 0.222761 | 2.59557 | 12.9306 | 2.14344 | 0.00504617 | 0.109796 | 0.000629391 | 2(Loss) | true |
