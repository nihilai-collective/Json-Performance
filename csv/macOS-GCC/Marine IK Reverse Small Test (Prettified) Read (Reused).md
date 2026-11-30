
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2142.65 | 0.104629 | 956.803ms | 18245 | 2560 | 184813 | 8120.7 | 0.035724 | 1(Win) | true |
| Jsonifier | 2017.75 | 0.113261 | 1007.01ms | 18245 | 4890 | 466473 | 8623.38 | 0.30085 | 2(Loss) | true |
| simdjson (reflection) | 1865.33 | 0.773968 | 1110.68ms | 18245 | 640 | 3.33582e+06 | 9328 | 1.40894 | 3(Loss) | true |
| Glaze | 1524.32 | 0.202523 | 1298.13ms | 18245 | 640 | 342031 | 11414.8 | 0.0665359 | 4(Loss) | true |
| simdjson (ondemand) | 1391.72 | 0.928388 | 1393.12ms | 18245 | 160 | 2.15559e+06 | 12502.4 | 0.566281 | 5(Loss) | true |
