
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 856.402 | 0.132821 | 1255.4ms | 4604 | 2560 | 118711 | 5126.94 | 0.11305 | 5.90185 | 24.1718 | 5.19179 | 0.00664359 | 0.000107583 | 4.41192e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 700.526 | 0.126368 | 1372.73ms | 4604 | 2560 | 160598 | 6267.74 | 0.346626 | 7.25187 | 29.6467 | 5.98806 | 0.00707919 | 0.000167059 | 7.373e-05 | 2(Loss) | true |
| Glaze | 656.474 | 0.112651 | 1423.04ms | 4604 | 30 | 1703.06 | 6688.33 | 0.0398545 | 7.75 | 33.2617 | 6.76292 | 0.00634955 | 5.06806e-05 | 7.24008e-06 | 3(Loss) | true |
| simdjson (ondemand) | 500.042 | 0.0873027 | 1620.08ms | 4604 | 4890 | 287356 | 8780.69 | 0.277917 | 10.099 | 40.0745 | 7.11219 | 0.00699183 | 0.000453593 | 0.000318208 | 4(Loss) | true |
