
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3629.47 | 0.136832 | 1407.91ms | 25388 | 1280 | 106650 | 6670.92 | 0.0278806 | 1.40088 | 6.28273 | 1.22207 | 0.00310041 | 2.95723e-05 | 1.514e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3159.31 | 0.198682 | 1511.57ms | 25388 | 160 | 37094.5 | 7663.67 | 0.0853138 | 1.60851 | 7.76552 | 1.2396 | 0.00339678 | 1.47708e-05 | 9.10863e-06 | 2(Loss) | true |
| Glaze | 2384.84 | 0.0584397 | 1752.61ms | 25388 | 4890 | 172134 | 10152.4 | 0.0522597 | 2.12009 | 9.67012 | 1.90119 | 0.00525388 | 3.06732e-05 | 1.28074e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2174.87 | 0.0694062 | 1856.12ms | 25388 | 4890 | 291943 | 11132.6 | 0.0390018 | 2.32379 | 10.0929 | 1.59578 | 0.00370206 | 3.01497e-05 | 1.33309e-05 | 4(Loss) | true |
