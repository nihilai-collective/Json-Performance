
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3276.81 | 0.0530576 | 281.893ms | 8051 | 160 | 247.294 | 2343.14 | 0.178128 | 0.747028 | 1(Win) | true |
| Jsonifier (two-stage) | 2811.36 | 0.237443 | 321.519ms | 8051 | 40 | 1682.07 | 2731.07 | 0.205775 | 0.871528 | 2(Loss) | true |
| simdjson (ondemand) | 2271.27 | 0.251321 | 382.531ms | 8051 | 1280 | 92391.3 | 3380.51 | 0.106333 | 1.08144 | 3(Loss) | true |
| simdjson (reflection) | 2216.95 | 0.0581642 | 385.967ms | 8051 | 80 | 324.631 | 3463.34 | 0.134443 | 1.1078 | 4(Loss) | true |
| Glaze | 1905.26 | 0.0476031 | 455.231ms | 8051 | 80 | 294.41 | 4029.91 | 0.0839883 | 1.2907 | 5(Loss) | true |
