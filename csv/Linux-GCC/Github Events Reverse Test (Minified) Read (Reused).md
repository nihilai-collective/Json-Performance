
----
### Github Events Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1138.67 | 0.053498 | 5759.87ms | 53331 | 320 | 182722 | 44666.6 | 0.0111533 | 4.44205 | 17.0065 | 3.28241 | 0.0133007 | 1.71687e-05 | 8.20348e-06 | 1(Win) | true |
| simdjson (ondemand) | 528.959 | 0.0789515 | 5618.61ms | 53331 | 640 | 3.68822e+06 | 96151.9 | 0.181565 | 9.56503 | 34.7271 | 6.97294 | 0.0595305 | 3.72966e-05 | 1.64656e-05 | 2(Loss) | true |
