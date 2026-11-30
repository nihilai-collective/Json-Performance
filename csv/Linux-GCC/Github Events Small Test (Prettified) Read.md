
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1608.75 | 0.164522 | 848.574ms | 2158 | 160 | 708.754 | 1279.28 | 0.148301 | 3.30444 | 11.6997 | 2.20389 | 0.000463392 | 7.2405e-05 | 2.8962e-05 | 1(Win) | true |
| simdjson (ondemand) | 1585.97 | 0.128827 | 854.744ms | 2158 | 640 | 1788.57 | 1297.65 | 0.190732 | 3.34431 | 11.9875 | 2.21919 | 0.000469184 | 0.000155671 | 7.45772e-05 | 2(Loss) | true |
