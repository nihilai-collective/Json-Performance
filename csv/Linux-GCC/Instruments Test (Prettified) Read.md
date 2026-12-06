
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3599.5 | 0.19933 | 5023.63ms | 183677 | 160 | 1.50553e+06 | 48664.6 | 0.00384021 | 0.687457 | 1(Win) | true |
| Jsonifier (two-stage) | 3509.47 | 0.209289 | 4995.12ms | 183677 | 1280 | 1.39678e+07 | 49912.9 | 0.00786275 | 0.705092 | 2(Loss) | true |
| simdjson (reflection) | 2678.91 | 0.0452851 | 6591.31ms | 183677 | 4890 | 4.28759e+06 | 65387.9 | 0.309402 | 0.923822 | 3(Loss) | true |
| Glaze | 2224.55 | 0.315705 | 7689.93ms | 183677 | 30 | 1.854e+06 | 78743.3 | 0.116868 | 1.11257 | 4(Loss) | true |
| simdjson (ondemand) | 2031.23 | 0.183175 | 8961.82ms | 183677 | 320 | 7.98496e+06 | 86237.4 | 0.00143864 | 1.21851 | 5(Loss) | true |
