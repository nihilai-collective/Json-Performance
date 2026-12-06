
----
### Canada Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1004.74 | 0.0953955 | 7826.07ms | 2251027 | 80 | 3.32356e+08 | 2.13663e+06 | 0.0936032 | 5.02129 | 24.691 | 4.83981 | 0.0126839 | 0.125474 | 0.000223287 | 1(Win) | true |
| simdjson (ondemand) | 917.667 | 0.105211 | 8485.57ms | 2251027 | 40 | 2.42311e+08 | 2.33935e+06 | 0.0385257 | 5.50658 | 29.0402 | 5.03731 | 0.0114679 | 0.150399 | 0.000128719 | 2(Loss) | true |
