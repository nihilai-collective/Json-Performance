
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2532.2 | 0.0922441 | 700.659ms | 18245 | 30 | 1205.28 | 6871.4 | 0.0976008 | 0.973821 | 1(Win) | true |
| Jsonifier (two-stage) | 2450.5 | 0.301312 | 693.473ms | 18245 | 1280 | 585900 | 7100.51 | 1.07074 | 1.00621 | 2(Loss) | true |
| simdjson (reflection) | 2207.29 | 0.171363 | 797.962ms | 18245 | 4890 | 892305 | 7882.87 | 0.417474 | 1.11768 | 3(Loss) | true |
| simdjson (ondemand) | 1838.12 | 0.159017 | 963.116ms | 18245 | 2560 | 580057 | 9466.1 | 0.00327226 | 1.34303 | 4(Loss) | true |
| Glaze | 1806.95 | 0.185338 | 975.788ms | 18245 | 1280 | 407694 | 9629.39 | 0.0487365 | 1.36622 | 5(Loss) | true |
