
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 823.488 | 0.0713723 | 7547.33ms | 2090234 | 40 | 1.19397e+08 | 2.42068e+06 | 0.0348372 | 6.13493 | 27.4693 | 5.62001 | 0.0278414 | 0.10468 | 0.000172517 | 1(Win) | true |
| simdjson (ondemand) | 794.092 | 0.0801329 | 7812.99ms | 2090234 | 80 | 3.23713e+08 | 2.51029e+06 | 0.0627422 | 6.34558 | 30.4198 | 5.62559 | 0.0231495 | 0.104302 | 0.000502306 | 2(Loss) | true |
