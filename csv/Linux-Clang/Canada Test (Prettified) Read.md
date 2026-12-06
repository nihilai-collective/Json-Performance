
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1972.75 | 0.149134 | 8097.18ms | 5373214 | 30 | 4.50189e+08 | 2.59754e+06 | 0.265673 | 2.56006 | 13.1884 | 2.44528 | 0.00546899 | 0.0607384 | 0.0010222 | 1(Win) | true |
| simdjson (ondemand) | 1824.93 | 0.082675 | 8732.86ms | 5373214 | 160 | 8.62272e+08 | 2.80794e+06 | 0.0403354 | 2.76109 | 13.8029 | 2.30648 | 0.00540627 | 0.0606318 | 0.00112732 | 2(Loss) | true |
