
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3304.55 | 0.12949 | 271.888ms | 9378 | 30 | 368.461 | 2706.43 | 0.0861401 | 0.741615 | 1(Win) | true |
| Jsonifier (two-stage) | 3189.32 | 0.0709024 | 289.975ms | 9378 | 40 | 158.128 | 2804.22 | 0.0472725 | 0.769205 | 2(Loss) | true |
| simdjson (reflection) | 2832.03 | 0.0703054 | 317.383ms | 9378 | 40 | 197.179 | 3158 | 0.0147751 | 0.867008 | 3(Loss) | true |
| Glaze | 2693.22 | 0.251783 | 346.702ms | 9378 | 1280 | 89482.9 | 3320.77 | 0.108338 | 0.912176 | 4(Loss) | true |
| simdjson (ondemand) | 2460.3 | 0.0648941 | 372.862ms | 9378 | 160 | 890.375 | 3635.14 | 0.0658936 | 0.998714 | 5(Loss) | true |
