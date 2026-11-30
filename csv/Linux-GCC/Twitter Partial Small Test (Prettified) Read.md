
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 7560.3 | 0.0993717 | 51.2606ms | 3808 | 160 | 36.4553 | 480.35 | 0.0520183 | 0.308794 | 1(Win) | true |
| Jsonifier (two-stage) | 7386.56 | 0.0528165 | 52.9028ms | 3808 | 640 | 43.1548 | 491.648 | 0.136154 | 0.31686 | 2(Loss) | true |
| simdjson (reflection) | 7248.51 | 0.131398 | 52.8465ms | 3808 | 80 | 34.6707 | 501.012 | 0.2025 | 0.323431 | 3(Loss) | true |
| Jsonifier | 7033.64 | 0.0766451 | 53.8086ms | 3808 | 640 | 100.226 | 516.317 | 0.0638129 | 0.332127 | 4(Loss) | true |
| Glaze | 3599.15 | 0.0764939 | 104.183ms | 3808 | 80 | 47.6581 | 1009.01 | 0.0781076 | 0.670286 | 5(Loss) | true |
