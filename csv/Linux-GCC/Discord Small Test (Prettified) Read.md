
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2292.76 | 0.138914 | 284.823ms | 6701 | 80 | 1199.35 | 2787.29 | 0.273263 | 1.06912 | 1(Win) | true |
| Jsonifier (two-stage) | 2101.15 | 0.0896542 | 306.567ms | 6701 | 80 | 594.834 | 3041.46 | 0.176822 | 1.16796 | 2(Loss) | true |
| simdjson (reflection) | 2062.78 | 0.130741 | 314.825ms | 6701 | 30 | 492.171 | 3098.03 | 0.00107594 | 1.18947 | 3(Loss) | true |
| Glaze | 1837.85 | 0.107887 | 350.011ms | 6701 | 40 | 562.933 | 3477.2 | 0.180547 | 1.33647 | 4(Loss) | true |
| simdjson (ondemand) | 1745.01 | 0.128613 | 366.898ms | 6701 | 30 | 665.545 | 3662.2 | 0.194249 | 1.40804 | 5(Loss) | true |
