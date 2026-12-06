
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2719.71 | 0.0812585 | 208.873ms | 5839 | 80 | 221.442 | 2047.46 | 0.0530863 | 0.898731 | 1(Win) | true |
| Jsonifier | 2632.1 | 0.0310808 | 215.928ms | 5839 | 320 | 138.358 | 2115.61 | 0.246843 | 0.929076 | 2(Loss) | true |
| simdjson (ondemand) | 2361.6 | 0.0705546 | 240.391ms | 5839 | 30 | 83.0299 | 2357.93 | 0.104721 | 1.03674 | 3(Loss) | true |
| simdjson (reflection) | 2271.25 | 0.180795 | 255.07ms | 5839 | 30 | 589.444 | 2451.73 | 0.0571351 | 1.07861 | 4(Loss) | true |
| Glaze | 1850.21 | 0.0573031 | 303.111ms | 5839 | 80 | 237.948 | 3009.66 | 0.0701414 | 1.32609 | 5(Loss) | true |
