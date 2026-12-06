
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1097.4 | 0.0579094 | 7292.13ms | 2251027 | 160 | 2.05329e+08 | 1.95621e+06 | 0.213407 | 4.6031 | 22.0173 | 4.24566 | 0.0124194 | 0.0756162 | 0.000191199 | 1(Win) | true |
| simdjson (ondemand) | 1029.37 | 0.0406287 | 7677.75ms | 2251027 | 160 | 1.14869e+08 | 2.08549e+06 | 0.0122857 | 4.90831 | 25.0306 | 4.14648 | 0.0115555 | 0.0764408 | 0.000100043 | 2(Loss) | true |
