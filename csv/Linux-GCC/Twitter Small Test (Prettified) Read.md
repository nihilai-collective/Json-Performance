
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2660.15 | 0.0736663 | 139.929ms | 3808 | 160 | 161.822 | 1365.18 | 0.0838503 | 0.912339 | 1(Win) | true |
| Jsonifier (two-stage) | 2496.93 | 0.181675 | 148.842ms | 3808 | 40 | 279.276 | 1454.42 | 0.247559 | 0.97326 | 2(Loss) | true |
| simdjson (reflection) | 2435.06 | 0.1249 | 154.84ms | 3808 | 80 | 277.579 | 1491.38 | 0.142283 | 0.998349 | 3(Loss) | true |
| Glaze | 2109.28 | 0.0637001 | 179.061ms | 3808 | 80 | 96.2272 | 1721.72 | 0.0973809 | 1.15522 | 4(Loss) | true |
| simdjson (ondemand) | 1438.29 | 0.0849617 | 259.396ms | 3808 | 80 | 368.161 | 2524.94 | 0.155195 | 1.70306 | 5(Loss) | true |
