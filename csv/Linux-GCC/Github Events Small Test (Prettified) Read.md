
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2410.88 | 0.0655413 | 91.949ms | 2158 | 320 | 100.168 | 853.641 | 0.360019 | 0.994727 | 1(Win) | true |
| simdjson (reflection) | 2233.78 | 0.268765 | 96.0512ms | 2158 | 4890 | 29983.1 | 921.321 | 0.971987 | 1.07551 | 2(Loss) | true |
| Glaze | 2117.19 | 0.0720553 | 103.509ms | 2158 | 160 | 78.4937 | 972.056 | 0.457951 | 1.13839 | 3(Loss) | true |
| Jsonifier (two-stage) | 2085.93 | 0.107574 | 107.737ms | 2158 | 160 | 180.236 | 986.625 | 0.18023 | 1.15566 | 4(Loss) | true |
| simdjson (ondemand) | 1630.75 | 0.3603 | 129.605ms | 2158 | 1280 | 26464.6 | 1262.01 | 0.456958 | 1.4869 | 5(Loss) | true |
