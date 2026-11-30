
----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10322 | 0.285092 | 956.135ms | 24893 | 320 | 13757.6 | 2299.92 | 0.0736982 | 0.507969 | 1.48652 | 0.211305 | 7.11796e-05 | 1.75752e-05 | 8.28546e-06 | 1(Win) | true |
| Glaze | 3858.49 | 0.0987507 | 1335.86ms | 24579 | 4890 | 175988 | 6075.01 | 0.0344964 | 1.34017 | 3.76179 | 0.442166 | 0.000359236 | 2.61916e-05 | 1.27963e-05 | 2(Loss) | true |
| simdjson (reflection) | 545.701 | 0.227165 | 5057.09ms | 24893 | 1280 | 1.25008e+07 | 43503.3 | 0.0283033 | 9.3684 | 35.583 | 5.71235 | 0.0091727 | 0.00010407 | 5.95674e-05 | 3(Loss) | true |
