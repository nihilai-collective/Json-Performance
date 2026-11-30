
----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2305.54 | 0.0826939 | 925.144ms | 4918 | 4890 | 13838.5 | 2034.3 | 0.00447503 | 2.26399 | 6.92965 | 1.07218 | 0.000333777 | 7.05226e-05 | 3.04378e-05 | 1(Win) | true |
| simdjson (reflection) | 1945.7 | 0.0718638 | 958.532ms | 4918 | 2560 | 7682.21 | 2410.53 | 0.0759291 | 2.67152 | 9.58662 | 0.794226 | 0.000670448 | 5.8141e-05 | 2.78791e-05 | 2(Loss) | true |
| Glaze | 1284.85 | 0.115298 | 1067.28ms | 4604 | 4890 | 75914 | 3417.31 | 0.0900898 | 4.03492 | 12.2183 | 0.967203 | 0.000547759 | 0.000100295 | 5.16133e-05 | 3(Loss) | true |
