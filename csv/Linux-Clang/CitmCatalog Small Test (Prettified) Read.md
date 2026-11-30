
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2403.03 | 0.186749 | 975.713ms | 5839 | 2560 | 47942.1 | 2317.28 | 0.360416 | 2.13214 | 8.40144 | 1.67666 | 0.000603699 | 4.47556e-05 | 1.15736e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2237.1 | 0.277251 | 989.673ms | 5839 | 1280 | 60962.5 | 2489.16 | 0.453252 | 2.28205 | 9.07827 | 1.5042 | 0.000706724 | 4.91041e-05 | 1.44502e-05 | 2(Loss) | true |
| Glaze | 1755.02 | 0.165903 | 1060.31ms | 5839 | 2560 | 70935.4 | 3172.9 | 0.539831 | 2.90941 | 11.2622 | 2.17503 | 0.00185164 | 4.29493e-05 | 1.35806e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1688.42 | 0.121969 | 1075ms | 5839 | 4890 | 79127.1 | 3298.05 | 0.143871 | 3.01201 | 11.317 | 1.75184 | 0.00103286 | 5.21492e-05 | 1.48147e-05 | 4(Loss) | true |
