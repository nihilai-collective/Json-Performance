
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2115.98 | 0.175779 | 5532.87ms | 466906 | 80 | 1.09462e+07 | 210435 | 0.126056 | 1(Win) | true |
| Jsonifier (two-stage) | 1836 | 0.0976505 | 6270.35ms | 466906 | 320 | 1.79478e+07 | 242525 | 0.0211157 | 2(Loss) | true |
| Glaze | 1704.02 | 0.0716122 | 6780.1ms | 466906 | 1280 | 4.48223e+07 | 261310 | 0.125059 | 3(Loss) | true |
| simdjson (reflection) | 1381.77 | 0.083255 | 8316.81ms | 466906 | 320 | 2.30332e+07 | 322250 | 0.0377205 | 4(Loss) | true |
| simdjson (ondemand) | 1057.58 | 0.265486 | 5479.89ms | 466906 | 30 | 3.74836e+07 | 421035 | 0.0546924 | 5(Loss) | true |
