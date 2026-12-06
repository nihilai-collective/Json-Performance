
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1395.76 | 0.0327493 | 1579.67ms | 11812 | 2560 | 17884.3 | 8070.74 | 0.110462 | 3.6892 | 17.4178 | 3.165 | 0.00472993 | 2.42404e-05 | 5.68807e-06 | 1(Win) | true |
| simdjson (ondemand) | 1102.73 | 0.0559278 | 1800.79ms | 11812 | 640 | 20890.2 | 10215.4 | 0.0367382 | 4.68717 | 19.3276 | 3.3096 | 0.00875011 | 1.67997e-05 | 3.70386e-06 | 2(Loss) | true |
