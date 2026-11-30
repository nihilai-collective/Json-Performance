
----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25934.8 | 0.121156 | 37.2851ms | 9255 | 160 | 27.2019 | 340.325 | 0.542856 | 0.0878316 | 1(Win) | true |
| Glaze | 4634.59 | 0.0365014 | 194.568ms | 9255 | 160 | 77.316 | 1904.43 | 0.0226394 | 0.526226 | 2(Loss) | true |
| simdjson (reflection) | 528.607 | 0.373513 | 1676.5ms | 9255 | 320 | 1.24465e+06 | 16697.2 | 0.983071 | 4.676 | 3(Loss) | true |
