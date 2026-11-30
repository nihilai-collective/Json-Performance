
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 977.302 | 0.074223 | 7582.85ms | 2090234 | 80 | 1.83358e+08 | 2.0397e+06 | 0.252395 | 5.17968 | 22.171 | 4.35836 | 0.0267411 | 0.0792506 | 0.000614668 | 1(Win) | true |
| simdjson (ondemand) | 934.346 | 0.0630926 | 7823.49ms | 2090234 | 160 | 2.89902e+08 | 2.13347e+06 | 0.0290249 | 5.38941 | 25.0931 | 4.35841 | 0.0221948 | 0.0788563 | 0.000461647 | 2(Loss) | true |
