
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1428.26 | 0.124306 | 1419.91ms | 18245 | 40 | 9173.08 | 12182.5 | 0.442659 | 1.73061 | 1(Win) | true |
| Jsonifier | 1257.51 | 0.12243 | 1604.97ms | 18245 | 30 | 8609.2 | 13836.7 | 0.0482044 | 1.9631 | 2(Loss) | true |
| Glaze | 530.383 | 0.192727 | 3483.46ms | 18245 | 1280 | 5.11687e+06 | 32806.1 | 0.778802 | 4.66392 | 3(Loss) | true |
| simdjson (ondemand) | 363.531 | 0.223424 | 4969.82ms | 18245 | 640 | 7.31888e+06 | 47863.3 | 0.352949 | 6.80631 | 4(Loss) | true |
