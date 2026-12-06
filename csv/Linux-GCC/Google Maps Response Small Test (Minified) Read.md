
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2010.16 | 0.124397 | 207.88ms | 4390 | 30 | 201.375 | 2082.73 | 0.0367971 | 1.21471 | 1(Win) | true |
| Jsonifier (two-stage) | 1926.39 | 0.093695 | 220.113ms | 4390 | 40 | 165.856 | 2173.3 | 0.0582492 | 1.26933 | 2(Loss) | true |
| Glaze | 1687.47 | 0.0647283 | 246.949ms | 4390 | 320 | 825.266 | 2481.01 | 0.237995 | 1.45146 | 3(Loss) | true |
| simdjson (reflection) | 1492.3 | 0.331258 | 285.094ms | 4390 | 1280 | 110550 | 2805.48 | 0.347428 | 1.64363 | 4(Loss) | true |
| simdjson (ondemand) | 1239.17 | 0.074124 | 337.888ms | 4390 | 80 | 501.739 | 3378.59 | 0.0595309 | 1.98189 | 5(Loss) | true |
