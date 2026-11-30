
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 6764.62 | 0.0770155 | 44.3463ms | 2889 | 320 | 31.4858 | 407.291 | 0.382928 | 0.34194 | 1(Win) | true |
| Jsonifier | 6626.18 | 0.115973 | 44.1826ms | 2889 | 160 | 37.205 | 415.8 | 0.0421053 | 0.348483 | 2(Loss) | true |
| simdjson (ondemand) | 6477.66 | 0.220706 | 45.9802ms | 2889 | 30 | 26.4368 | 425.333 | 0.0626566 | 0.35874 | 3(Loss) | true |
| simdjson (reflection) | 6150.97 | 0.0566274 | 47.6197ms | 2889 | 640 | 41.1757 | 447.923 | 0.217796 | 0.378274 | 4(Loss) | true |
| Glaze | 3015.75 | 0.0370054 | 95.0027ms | 2889 | 640 | 73.1498 | 913.591 | 0.444244 | 0.796189 | 5(Loss) | true |
