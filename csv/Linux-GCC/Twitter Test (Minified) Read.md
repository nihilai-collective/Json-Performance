
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2468.49 | 0.0579921 | 9594.73ms | 466906 | 2560 | 2.80139e+07 | 180384 | 0.0671321 | 2.04351 | 6.97153 | 1.20756 | 0.0104725 | 0.00279597 | 1.00437e-05 | 1(Win) | true |
| simdjson (ondemand) | 2458.99 | 0.0430532 | 9641.9ms | 466906 | 2560 | 1.55595e+07 | 181081 | 0.149482 | 2.05468 | 7.46758 | 1.18708 | 0.00715925 | 0.00573372 | 7.02263e-06 | 2(Loss) | true |
