
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3076.32 | 0.0421186 | 302.076ms | 9378 | 80 | 119.949 | 2907.22 | 0.39107 | 0.797248 | 1(Win) | true |
| Jsonifier | 3034.79 | 0.0598254 | 301.127ms | 9378 | 80 | 248.671 | 2947.01 | 0.155058 | 0.808328 | 2(Loss) | true |
| simdjson (reflection) | 2782.25 | 0.073659 | 327.343ms | 9378 | 30 | 168.19 | 3214.5 | 0.0538933 | 0.882004 | 3(Loss) | true |
| Glaze | 2548.4 | 0.27439 | 356.623ms | 9378 | 1280 | 118695 | 3509.49 | 0.0775064 | 0.96394 | 4(Loss) | true |
| simdjson (ondemand) | 2344.68 | 0.10813 | 389.732ms | 9378 | 80 | 1360.93 | 3814.4 | 0.231478 | 1.04822 | 5(Loss) | true |
