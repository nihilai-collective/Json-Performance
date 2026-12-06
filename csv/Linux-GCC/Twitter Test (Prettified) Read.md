
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2376.57 | 0.0933869 | 6494.12ms | 631514 | 320 | 1.79221e+07 | 253416 | 0.130366 | 1.0416 | 1(Win) | true |
| simdjson (reflection) | 2272.07 | 0.22884 | 6883.83ms | 631514 | 30 | 1.10385e+07 | 265071 | 0.411497 | 1.08953 | 2(Loss) | true |
| Jsonifier (two-stage) | 2112.09 | 0.249278 | 7310.01ms | 631514 | 30 | 1.51576e+07 | 285149 | 0.131198 | 1.17204 | 3(Loss) | true |
| Glaze | 1764.85 | 0.136451 | 8566.14ms | 631514 | 160 | 3.46918e+07 | 341253 | 0.293503 | 1.40269 | 4(Loss) | true |
| simdjson (ondemand) | 1320.49 | 0.132428 | 5865.27ms | 631514 | 640 | 2.33474e+08 | 456088 | 0.296881 | 1.87476 | 5(Loss) | true |
