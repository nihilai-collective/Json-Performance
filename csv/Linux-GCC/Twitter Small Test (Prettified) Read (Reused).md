
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2879.07 | 0.0928486 | 133.624ms | 3808 | 80 | 109.731 | 1261.38 | 0.00990884 | 0.840484 | 1(Win) | true |
| Jsonifier (two-stage) | 2714 | 0.117178 | 142.236ms | 3808 | 160 | 393.356 | 1338.09 | 0.0695469 | 0.893458 | 2(Loss) | true |
| simdjson (reflection) | 2601.45 | 0.125169 | 148.775ms | 3808 | 160 | 488.516 | 1395.99 | 0.0797563 | 0.933868 | 3(Loss) | true |
| Glaze | 2250.51 | 0.0896496 | 171.03ms | 3808 | 40 | 83.7122 | 1613.67 | 0.0335785 | 1.08181 | 4(Loss) | true |
| simdjson (ondemand) | 1491.86 | 0.0619398 | 251.486ms | 3808 | 160 | 363.745 | 2434.27 | 0.015146 | 1.64038 | 5(Loss) | true |
