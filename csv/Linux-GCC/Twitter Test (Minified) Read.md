
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1888.61 | 0.0648158 | 7190.72ms | 264040 | 2560 | 1.91187e+07 | 133330 | 0.0522153 | 2.67826 | 9.45415 | 1.72216 | 0.0111327 | 0.000336033 | 4.04472e-05 | 1(Win) | true |
| simdjson (ondemand) | 1785.23 | 0.0410362 | 7646.85ms | 264040 | 2560 | 8.57686e+06 | 141051 | 0.0347687 | 2.82398 | 10.6462 | 1.82532 | 0.0070775 | 7.85747e-05 | 1.71154e-05 | 2(Loss) | true |
