
----
### Google Maps Response Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1615.85 | 0.14069 | 2301.6ms | 25388 | 80 | 35552.8 | 14984 | 0.0195246 | 3.19349 | 14.1684 | 2.77698 | 0.00657299 | 1.77249e-05 | 8.3701e-06 | 1(Win) | true |
| simdjson (ondemand) | 1542.71 | 0.0446327 | 2345.59ms | 25388 | 1280 | 62806.8 | 15694.4 | 0.0960011 | 3.30063 | 15.3554 | 2.72759 | 0.00703097 | 1.05857e-05 | 2.58488e-06 | 2(Loss) | true |
