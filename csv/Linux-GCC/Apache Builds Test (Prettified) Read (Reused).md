
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2668.45 | 0.0509429 | 6475.71ms | 124597 | 640 | 329339 | 44529.6 | 0.0254261 | 1.90604 | 9.08677 | 1.52205 | 0.00433257 | 3.98786e-06 | 1.1161e-06 | 1(Win) | true |
| simdjson (ondemand) | 2093.99 | 0.0208262 | 7659.26ms | 124597 | 2560 | 357542 | 56745.7 | 0.00199703 | 2.4215 | 9.54419 | 1.73146 | 0.00642211 | 9.13884e-06 | 4.72461e-06 | 2(Loss) | true |
