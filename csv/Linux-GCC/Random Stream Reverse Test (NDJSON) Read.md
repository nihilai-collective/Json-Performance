
----
### Random Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 926.716 | 0.0723151 | 7763.9ms | 4506447 | 40 | 4.49877e+08 | 4.63754e+06 | 0.0101566 | 5.45013 | 25.8845 | 5.15829 | 0.0180177 | 0.0808344 | 0.00518839 | 1(Win) | true |
| simdjson (ondemand) | 519.434 | 0.0491485 | 6179.87ms | 4506447 | 30 | 4.96078e+08 | 8.27378e+06 | 0.0925245 | 9.72523 | 40.0533 | 7.88778 | 0.0336567 | 0.0791966 | 0.0107906 | 2(Loss) | true |
