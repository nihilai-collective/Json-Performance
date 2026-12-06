
----
### Canada Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 856.719 | 0.0747778 | 7789.41ms | 2251027 | 80 | 2.8088e+08 | 2.50578e+06 | 0.0902096 | 5.89797 | 29.6179 | 6.01258 | 0.0133651 | 0.149676 | 0.000497923 | 1(Win) | true |
| simdjson (ondemand) | 786.8 | 0.0628146 | 8493.8ms | 2251027 | 160 | 4.69974e+08 | 2.72845e+06 | 0.365897 | 6.41117 | 33.9533 | 6.2074 | 0.0123257 | 0.174351 | 0.000341047 | 2(Loss) | true |
