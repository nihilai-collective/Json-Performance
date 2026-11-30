
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13690.2 | 0.0424623 | 8431.73ms | 2251027 | 320 | 1.41874e+06 | 156809 | 0.0509077 | 0.369318 | 1.74254 | 0.110614 | 0.00193974 | 0.024804 | 2.47942e-06 | 1(Win) | true |
| simdjson (stage-1) | 11953.9 | 0.0719699 | 9571.09ms | 2251027 | 160 | 2.67277e+06 | 179585 | 0.00906175 | 0.42825 | 1.89627 | 0.0806455 | 0.00107882 | 0.0243467 | 1.09117e-06 | 2(Loss) | true |
