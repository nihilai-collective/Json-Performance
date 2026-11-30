
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1804.78 | 0.0880866 | 234.591ms | 4390 | 160 | 668.066 | 2319.74 | 0.0973576 | 1.35543 | 1(Win) | true |
| Jsonifier (two-stage) | 1669.13 | 0.0858759 | 253.478ms | 4390 | 40 | 185.589 | 2508.28 | 0.0209263 | 1.46743 | 2(Loss) | true |
| Glaze | 1636.14 | 0.141961 | 268.591ms | 4390 | 40 | 527.823 | 2558.85 | 0.144152 | 1.49691 | 3(Loss) | true |
| simdjson (reflection) | 1384.46 | 0.0759126 | 298.846ms | 4390 | 40 | 210.794 | 3024.03 | 0.537202 | 1.77186 | 4(Loss) | true |
| simdjson (ondemand) | 1198.59 | 0.187871 | 360.431ms | 4390 | 30 | 1291.9 | 3492.97 | 0.447463 | 2.0492 | 5(Loss) | true |
