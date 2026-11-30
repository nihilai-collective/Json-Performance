
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2975.4 | 0.0813035 | 182.881ms | 3370 | 80 | 61.6987 | 1080.15 | 0.169244 | 0.811116 | 1(Win) | true |
| Jsonifier (two-stage) | 2755.3 | 0.0493489 | 238.561ms | 3370 | 160 | 53.0149 | 1166.44 | 0.115603 | 0.877815 | 2(Loss) | true |
| Glaze | 2513.59 | 0.136117 | 143.113ms | 3370 | 30 | 90.869 | 1278.6 | 0.0782718 | 0.964372 | 3(Loss) | true |
| simdjson (ondemand) | 2479.27 | 0.341468 | 143.619ms | 3370 | 30 | 587.803 | 1296.3 | 0.0257208 | 0.977745 | 4(Loss) | true |
| simdjson (reflection) | 2352.19 | 0.0638883 | 150.212ms | 3370 | 320 | 243.841 | 1366.33 | 0.0171565 | 1.0307 | 5(Loss) | true |
